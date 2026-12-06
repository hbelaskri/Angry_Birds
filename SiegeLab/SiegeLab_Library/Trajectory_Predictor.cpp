#include "pch.h"

#include "Trajectory_Predictor.h"

#include <cstddef>

#include "raylib.h"

namespace
{

    constexpr cyclone::real kTimeStep = 1.0f / 60.0f;
    constexpr int           kMaxSteps = 240;   
    constexpr unsigned      kMaxContacts = 16;


    constexpr cyclone::real kStandardMass = 1.0f;
    constexpr cyclone::real kStandardRadius = 0.28f;
    constexpr cyclone::real kHeavyMass = 2.0f;
    constexpr cyclone::real kHeavyRadius = 0.36f;

}  

void TrajectoryPredictor::SetObstacles(
    const std::vector<ObstacleSnapshot>& _obstacles)
{
    m_obstacles = _obstacles;
}

TrajectoryResult TrajectoryPredictor::PredictUntilFirstContact(
    const ShotSettings& _shot) const
{
    return Predict(MakeLaunch(_shot), kMaxSteps);
}

TrajectoryResult TrajectoryPredictor::Predict(const GhostLaunch& _launch,
    int _max_steps) const
{
    std::vector<GhostObstacle> obstacles(m_obstacles.size());
    for (std::size_t index = 0; index < obstacles.size(); ++index)
    {
        ConfigureObstacle(m_obstacles[index], obstacles[index]);
    }
    GhostBody ghost(_launch);
    TrajectoryResult result;
    result.points.push_back(ghost.GetPosition());

    for (int step = 1; step <= _max_steps; ++step)
    {
        ghost.Step(kTimeStep);
        result.points.push_back(ghost.GetPosition());
        if (DetectContact(ghost, obstacles, result))
        {
            result.hit_step = step;
            break;
        }
    }
    return result;
}

void TrajectoryPredictor::Draw(const TrajectoryResult& _result) const
{
    for (const cyclone::Vector3& point : _result.points)
    {
        const Vector3 dot = { static_cast<float>(point.x),
                             static_cast<float>(point.y),
                             static_cast<float>(point.z) };
        DrawSphere(dot, 0.05f, Fade(WHITE, 0.6f));
    }
    if (_result.hit != TrajectoryHit::kNone)
    {
        const cyclone::Vector3& contact = _result.contact_point;
        DrawSphere(Vector3{ static_cast<float>(contact.x),
                           static_cast<float>(contact.y),
                           static_cast<float>(contact.z) },
            0.12f, RED);
    }
}

GhostLaunch TrajectoryPredictor::MakeLaunch(const ShotSettings& _shot) const
{
    const bool heavy = _shot.projectile_kind == ProjectileKind::kHeavy;
    GhostLaunch launch;

    launch.start = _shot.origin;
    launch.velocity = _shot.direction * _shot.speed;
    launch.mass = heavy ? kHeavyMass : kStandardMass;
    launch.radius = heavy ? kHeavyRadius : kStandardRadius;
    return launch;
}

void TrajectoryPredictor::ConfigureObstacle(const ObstacleSnapshot& _snapshot,
    GhostObstacle& _obstacle) const
{
    _obstacle.body.setInverseMass(0.0f);
    _obstacle.body.setPosition(_snapshot.position);
    _obstacle.body.setOrientation(_snapshot.orientation);
    _obstacle.body.calculateDerivedData();

    _obstacle.box.body = &_obstacle.body;
    _obstacle.box.halfSize = _snapshot.half_size;
    _obstacle.box.calculateInternals();
}

bool TrajectoryPredictor::DetectContact(
    const GhostBody& _ghost, const std::vector<GhostObstacle>& _obstacles,
    TrajectoryResult& _result) const
{
    cyclone::Contact contacts[kMaxContacts];
    cyclone::CollisionData data{};
    data.contactArray = contacts;
    data.reset(kMaxContacts);

    const unsigned ground_contacts = TestColliders(_ghost, _obstacles, data);
    if (data.contactCount == 0)
    {
        return false;
    }
    const unsigned deepest = FindDeepest(contacts, data.contactCount);
    _result.hit = deepest < ground_contacts ? TrajectoryHit::kGround
        : TrajectoryHit::kObstacle;
    _result.contact_point = contacts[deepest].contactPoint;
    return true;
}

unsigned TrajectoryPredictor::TestColliders(
    const GhostBody& _ghost, const std::vector<GhostObstacle>& _obstacles,
    cyclone::CollisionData& _data) const
{
    cyclone::CollisionPlane ground;
    ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
    ground.offset = 0.0f;

    const unsigned ground_contacts = cyclone::CollisionDetector::
        sphereAndHalfSpace(_ghost.GetSphere(), ground, &_data);
    for (const GhostObstacle& obstacle : _obstacles)
    {
        if (_data.hasMoreContacts())
        {
            cyclone::CollisionDetector::boxAndSphere(obstacle.box,
                _ghost.GetSphere(), &_data);
        }
    }
    return ground_contacts;
}

unsigned TrajectoryPredictor::FindDeepest(const cyclone::Contact* _contacts,
    unsigned _count) const
{
    unsigned deepest = 0;
    for (unsigned index = 1; index < _count; ++index)
    {
        if (_contacts[index].penetration > _contacts[deepest].penetration)
        {
            deepest = index;
        }
    }
    return deepest;
}