#include "dependencies.h"
#include "DamageSystem.h"

DamageSystem::DamageSystem(SceneObjects* _scene)
    : m_scene(_scene)
{
}

// Declare une cage a surveiller (on ne casse que des ID connus).
void DamageSystem::AddCage(EntityId _id, cyclone::real _break_speed)
{
  m_cages.push_back(CageTarget{_id, _break_speed, false});
}

void DamageSystem::SetAudio(IAudioCommands* _audio)
{
  m_audio = _audio;
}

void DamageSystem::Clear()
{
  m_cages.clear();
  m_break_count = 0;
}

// Seuls les Enter comptent : un contact au repos ne produit pas de Enter,
// donc il ne casse jamais la cage.
void DamageSystem::OnCollision(const physics::CollisionEvent& _event)
{
  if (_event.type != physics::CollisionEventType::kEnter)
  {
    return;
  }
  for (CageTarget& cage : m_cages)
  {
    if (cage.broken || !Involves(_event, cage.id) ||
        _event.impact_speed < cage.break_speed)
    {
      continue;
    }
    cage.broken = true;
    ++m_break_count;
    if (m_audio != nullptr)
    {
      m_audio->PlayCageBreak();
    }
    if (m_scene != nullptr)
    {
      m_scene->requestRemove(cage.id);
    }
  }
}

int DamageSystem::GetBreakCount() const
{
  return m_break_count;
}

bool DamageSystem::Involves(const physics::CollisionEvent& _event,
                            EntityId _id) const
{
  return _event.first == _id || _event.second == _id;
}
