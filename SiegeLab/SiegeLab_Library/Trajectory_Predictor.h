#ifndef SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_
#define SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_

#include <vector>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>
#include <cyclone/core.h>

#include "Ghost_Body.h"
#include "Obstacle_Snapshot.h"
#include "Shot_Settings.h"


enum class TrajectoryHit
{
    kNone = 0,  
    kGround,
    kObstacle,
};

struct TrajectoryResult
{
    std::vector<cyclone::Vector3> points;
    TrajectoryHit                 hit = TrajectoryHit::kNone;
    int                           hit_step = 0; 
    cyclone::Vector3              contact_point;  
};

class TrajectoryPredictor
{
public:
    void SetObstacles(const std::vector<ObstacleSnapshot>& _obstacles);
    TrajectoryResult PredictUntilFirstContact(const ShotSettings& _shot) const;
    TrajectoryResult Predict(const GhostLaunch& _launch, int _max_steps) const;
    void Draw(const TrajectoryResult& _result) const;

private:
 
    struct GhostObstacle
    {
        cyclone::RigidBody    body{};
        cyclone::CollisionBox box{};
    };

    GhostLaunch MakeLaunch(const ShotSettings& _shot) const;
    void ConfigureObstacle(const ObstacleSnapshot& _snapshot,
        GhostObstacle& _obstacle) const;
    bool DetectContact(const GhostBody& _ghost,
        const std::vector<GhostObstacle>& _obstacles,
        TrajectoryResult& _result) const;
    unsigned TestColliders(const GhostBody& _ghost,
        const std::vector<GhostObstacle>& _obstacles,
        cyclone::CollisionData& _data) const;
    unsigned FindDeepest(const cyclone::Contact* _contacts,
        unsigned _count) const;

    std::vector<ObstacleSnapshot> m_obstacles;
};

#endif 