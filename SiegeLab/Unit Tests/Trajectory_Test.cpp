#include "pch.h"

#include <vector>

#include <cyclone/body.h>
#include <cyclone/core.h>

#include "Ghost_Body.h"
#include "Launcher.h"
#include "Obstacle_Snapshot.h"
#include "Trajectory_Predictor.h"

namespace
{

    constexpr int   kStepLimit = 120;
    constexpr float kExactTolerance = 1e-4f;
    constexpr float kStepTolerance = 0.005f;

    GhostLaunch MakeFreeLaunch(const cyclone::Vector3& _start,
        const cyclone::Vector3& _velocity,
        cyclone::real _radius)
    {
        GhostLaunch launch;
        launch.start = _start;
        launch.velocity = _velocity;
        launch.radius = _radius;
        launch.acceleration = cyclone::Vector3(0.0f, 0.0f, 0.0f);
        launch.damping = 1.0f;
        return launch;
    }

    void ExpectVector(const cyclone::Vector3& _vector, float _x, float _y,
        float _z, float _tolerance)
    {
        EXPECT_NEAR(_vector.x, _x, _tolerance);
        EXPECT_NEAR(_vector.y, _y, _tolerance);
        EXPECT_NEAR(_vector.z, _z, _tolerance);
    }

}  

TEST(Trajectory, T01_StartsAtLauncher)
{
    TrajectoryPredictor predictor;
    GhostLaunch launch;
    launch.start = cyclone::Vector3(-8.0f, 1.0f, 0.0f);
    launch.velocity = cyclone::Vector3(10.0f, 5.0f, 0.0f);
    launch.radius = 0.20f;

    const TrajectoryResult result = predictor.Predict(launch, kStepLimit);

    ASSERT_FALSE(result.points.empty());
    ExpectVector(result.points.front(), -8.0f, 1.0f, 0.0f, kExactTolerance);
}

TEST(Trajectory, T02_StopsAtFirstGroundContact)
{
    TrajectoryPredictor predictor;
    const GhostLaunch launch = MakeFreeLaunch(
        cyclone::Vector3(0.0f, 1.51f, 0.0f),
        cyclone::Vector3(0.0f, -1.0f, 0.0f), 0.50f);

    const TrajectoryResult result = predictor.Predict(launch, kStepLimit);

    EXPECT_EQ(result.hit, TrajectoryHit::kGround);
    EXPECT_EQ(result.hit_step, 61);
    EXPECT_EQ(result.points.size(), 62u);
    EXPECT_NEAR(result.points.back().y, 0.4933f, kStepTolerance);
    EXPECT_NEAR(result.contact_point.y, 0.0f, 0.01f);
}

TEST(Trajectory, T03_DoesNotModifyPhysicsState)
{
    cyclone::RigidBody witness{};
    witness.setMass(1.0f);
    witness.setPosition(-8.0f, 1.0f, 0.0f);
    witness.setVelocity(12.0f, 5.0f, 0.0f);
    TrajectoryPredictor predictor;
    GhostLaunch launch;
    launch.start = witness.getPosition();
    launch.velocity = witness.getVelocity();

    const TrajectoryResult result = predictor.Predict(launch, 20);

    EXPECT_EQ(result.points.size(), 21u);
    EXPECT_EQ(result.hit, TrajectoryHit::kNone);
    ExpectVector(witness.getPosition(), -8.0f, 1.0f, 0.0f, kExactTolerance);
    ExpectVector(witness.getVelocity(), 12.0f, 5.0f, 0.0f, kExactTolerance);
}

TEST(Trajectory, T04_StopsAtNearestObstacle)
{
    ObstacleSnapshot box;
    box.position = cyclone::Vector3(0.0f, 1.0f, 0.0f);
    box.half_size = cyclone::Vector3(0.25f, 0.25f, 0.25f);
    TrajectoryPredictor predictor;
    predictor.SetObstacles({ box });
    const GhostLaunch launch = MakeFreeLaunch(
        cyclone::Vector3(-2.03f, 1.0f, 0.0f),
        cyclone::Vector3(3.0f, 0.0f, 0.0f), 0.20f);

    const TrajectoryResult result = predictor.Predict(launch, kStepLimit);

    EXPECT_EQ(result.hit, TrajectoryHit::kObstacle);
    EXPECT_EQ(result.hit_step, 32);
    EXPECT_LE(result.points.size(), 33u);
    EXPECT_NEAR(result.points.back().x, -0.43f, kStepTolerance);
}