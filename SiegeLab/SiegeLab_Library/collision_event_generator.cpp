#include "pch.h"
#include "collision_event_generator.h"
#include <algorithm>
#include <utility>

namespace physics
{
    std::vector<CollisionEvent> CollisionEventGenerator::ProcessStep(
        const std::vector<ContactSnapshot>& _contacts,
        std::uint64_t _step_index,
        bool _coverage_complete)
    {
        std::vector<CollisionEvent> events{};
        const auto contacts = AggregateContacts(_contacts);

        for (const ContactSnapshot& contact : contacts)
        {
            ProcessContact(contact, _step_index, events);
        }

        ProcessMissing(
            contacts, _step_index, _coverage_complete, events);

        std::erase_if(m_pairs,
            [](const CollisionPairState& _pair)
            {
                return !_pair.active;
            });

        return events;
    }

    ContactSnapshot CollisionEventGenerator::Canonicalize(
        ContactSnapshot _contact) const
    {
        const EntityId first = _contact.first;
        const EntityId second = _contact.second;

        if (first.slot > second.slot ||
            (first.slot == second.slot &&
                first.generation > second.generation))
        {
            std::swap(_contact.first, _contact.second);
            _contact.normal *= -1;
        }

        return _contact;
    }

    bool CollisionEventGenerator::SamePair(
        const ContactSnapshot& _first,
        const ContactSnapshot& _second) const
    {
        return _first.first == _second.first &&
            _first.second == _second.second;
    }

    std::vector<ContactSnapshot>
        CollisionEventGenerator::AggregateContacts(
            const std::vector<ContactSnapshot>& _contacts) const
    {
        std::vector<ContactSnapshot> result{};

        for (const ContactSnapshot& contact : _contacts)
        {
            MergeContact(Canonicalize(contact), result);
        }

        return result;
    }

    void CollisionEventGenerator::MergeContact(
        const ContactSnapshot& _contact,
        std::vector<ContactSnapshot>& _contacts) const
    {
        for (ContactSnapshot& current : _contacts)
        {
            if (SamePair(current, _contact))
            {
                if (_contact.closing_speed > current.closing_speed)
                {
                    current = _contact;
                }
                return;
            }
        }

        _contacts.push_back(_contact);
    }

    CollisionPairState& CollisionEventGenerator::GetPair(
        const ContactSnapshot& _contact)
    {
        for (CollisionPairState& pair : m_pairs)
        {
            if (SamePair(pair.last_contact, _contact))
            {
                return pair;
            }
        }

        m_pairs.push_back({
            .last_contact = _contact
            });

        return m_pairs.back();
    }

    void CollisionEventGenerator::ProcessContact(
        const ContactSnapshot& _contact, std::uint64_t _step_index,
        std::vector<CollisionEvent>& _events)
    {
        CollisionPairState& pair = GetPair(_contact);
        pair.last_contact = _contact;
        pair.missing_steps = 0;
        if (!pair.active && _contact.closing_speed >= kEnterSpeed)
        {
            pair.active = true;
            pair.quiet_steps = 0;
            _events.push_back(CreateEvent(
                CollisionEventType::kEnter, _contact, _step_index));
            return;
        }
        if (!pair.active) return;
        pair.quiet_steps = _contact.closing_speed <= kQuietSpeed
            ? pair.quiet_steps + 1 : 0;
        if (pair.quiet_steps >= kQuietSteps)
        {
            pair.active = false;
            _events.push_back(CreateEvent(
                CollisionEventType::kExit, _contact, _step_index));
        }
    }

    bool CollisionEventGenerator::ContainsPair(
        const std::vector<ContactSnapshot>& _contacts,
        const ContactSnapshot& _contact) const
    {
        for (const ContactSnapshot& contact : _contacts)
        {
            if (SamePair(contact, _contact))
            {
                return true;
            }
        }

        return false;
    }

    void CollisionEventGenerator::ProcessMissing(
        const std::vector<ContactSnapshot>& _contacts,
        std::uint64_t _step_index,
        bool _coverage_complete,
        std::vector<CollisionEvent>& _events)
    {
        for (CollisionPairState& pair : m_pairs)
        {
            if (pair.active &&
                !ContainsPair(_contacts, pair.last_contact))
            {
                UpdateMissingPair(
                    pair, _step_index, _coverage_complete, _events);
            }
        }
    }

    void CollisionEventGenerator::UpdateMissingPair(
        CollisionPairState& _pair,
        std::uint64_t _step_index,
        bool _coverage_complete,
        std::vector<CollisionEvent>& _events)
    {
        _pair.quiet_steps = 0;

        if (!_coverage_complete)
        {
            _pair.missing_steps = 0;
            return;
        }

        ++_pair.missing_steps;

        if (_pair.missing_steps >= kMissingSteps)
        {
            _pair.active = false;
            _events.push_back(CreateEvent(
                CollisionEventType::kExit,
                _pair.last_contact, _step_index));
        }
    }

    CollisionEvent CollisionEventGenerator::CreateEvent(
        CollisionEventType _type,
        const ContactSnapshot& _contact,
        std::uint64_t _step_index) const
    {
        return {
            .type = _type,
            .first = _contact.first,
            .second = _contact.second,
            .point = _contact.point,
            .normal = _contact.normal,
            .impact_speed = _contact.closing_speed,
            .step_index = _step_index
        };
    }

    void CollisionEventGenerator::Reset()
    {
        m_pairs.clear();
    }

    void CollisionEventGenerator::RemoveEntity(EntityId _id)
    {
        std::erase_if(m_pairs,
            [_id](const CollisionPairState& _pair)
            {
                return _pair.last_contact.first == _id ||
                    _pair.last_contact.second == _id;
            });
    }
}