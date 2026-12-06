#include "pch.h"

#include <cmath>

#include "Camera_Manager.h"
#include "Input_Snapshot.h"
#include "Launcher.h"
#include "Orbit_Camera.h"

namespace
{

    constexpr float kPositionTolerance = 1e-3f;
    constexpr float kAngleTolerance = 1e-3f;

    OrbitSettings MakeSettings(Vector3 _target, float _distance)
    {
        OrbitSettings settings;
        settings.target = _target;
        settings.distance = _distance;
        settings.yaw = 0.0f;
        settings.pitch = 0.0f;
        settings.pitch_limits = { -80.0f, 80.0f };
        return settings;
    }

    void ExpectPosition(const OrbitCamera& _camera, float _x, float _y,
        float _z)
    {
        const Vector3 position = _camera.GetCamera().position;
        EXPECT_NEAR(position.x, _x, kPositionTolerance);
        EXPECT_NEAR(position.y, _y, kPositionTolerance);
        EXPECT_NEAR(position.z, _z, kPositionTolerance);
    }

    float DistanceToTarget(const Camera3D& _camera)
    {
        const float dx = _camera.position.x - _camera.target.x;
        const float dy = _camera.position.y - _camera.target.y;
        const float dz = _camera.position.z - _camera.target.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    class FixedCamera : public ICameraController
    {
    public:
        void     Update(const InputSnapshot&, float) override {}
        Camera3D GetCamera() const override
        {
            Camera3D camera = {};
            camera.position = Vector3{ 5.0f, 2.0f, 5.0f };
            return camera;
        }
        void     Reset() override {}
    };

}  

TEST(Camera, C01_TargetAndRadiusRemainStable)
{
    OrbitCamera camera(MakeSettings({ 2.0f, 1.0f, 0.0f }, 10.0f));

    camera.SetAngles(0.0f, 20.0f);
    ExpectPosition(camera, 2.0f, 4.4202f, 9.3969f);
    camera.SetAngles(90.0f, 30.0f);
    ExpectPosition(camera, 10.6603f, 6.0f, 0.0f);

    const Camera3D result = camera.GetCamera();
    EXPECT_FLOAT_EQ(result.target.x, 2.0f);
    EXPECT_FLOAT_EQ(result.target.y, 1.0f);
    EXPECT_FLOAT_EQ(result.target.z, 0.0f);
    EXPECT_NEAR(DistanceToTarget(result), 10.0f, kPositionTolerance);
}

TEST(Camera, C02_PitchAndZoomAreClamped)
{
    OrbitSettings settings = MakeSettings({ 0.0f, 0.0f, 0.0f }, 10.0f);
    settings.pitch_limits = { 10.0f, 80.0f };
    OrbitCamera camera(settings);

    camera.SetAngles(0.0f, -30.0f);
    camera.SetDistance(2.0f);
    EXPECT_NEAR(camera.GetPitch(), 10.0f, kAngleTolerance);
    EXPECT_NEAR(camera.GetDistance(), 4.0f, kAngleTolerance);

    camera.SetAngles(0.0f, 100.0f);
    camera.SetDistance(40.0f);
    EXPECT_NEAR(camera.GetPitch(), 80.0f, kAngleTolerance);
    EXPECT_NEAR(camera.GetDistance(), 25.0f, kAngleTolerance);
}

TEST(Camera, C03_FullTurnReturnsToSamePose)
{
    OrbitCamera camera(MakeSettings({ 0.0f, 0.0f, 0.0f }, 10.0f));

    camera.SetAngles(30.0f, 20.0f);
    const Vector3 before = camera.GetCamera().position;
    camera.SetAngles(390.0f, 20.0f);
    const Vector3 after = camera.GetCamera().position;

    EXPECT_NEAR(before.x, 4.6985f, kPositionTolerance);
    EXPECT_NEAR(before.y, 3.4202f, kPositionTolerance);
    EXPECT_NEAR(before.z, 8.1380f, kPositionTolerance);
    EXPECT_NEAR(after.x, before.x, 1e-4f);
    EXPECT_NEAR(after.y, before.y, 1e-4f);
    EXPECT_NEAR(after.z, before.z, 1e-4f);
}

TEST(Camera, C04_RotationSpeedUsesDeltaTime)
{
    OrbitSettings settings = MakeSettings({ 0.0f, 0.0f, 0.0f }, 10.0f);
    settings.angular_speed = 90.0f;
    OrbitCamera one_step(settings);
    OrbitCamera two_steps(settings);
    InputSnapshot input;
    input.held[InputSnapshot::kCameraRight] = true;

    one_step.Update(input, 0.5f);
    two_steps.Update(input, 0.25f);
    two_steps.Update(input, 0.25f);

    EXPECT_NEAR(one_step.GetYaw(), 45.0f, kAngleTolerance);
    EXPECT_NEAR(two_steps.GetYaw(), 45.0f, kAngleTolerance);
    ExpectPosition(one_step, 7.0711f, 0.0f, 7.0711f);
    ExpectPosition(two_steps, 7.0711f, 0.0f, 7.0711f);
}

TEST(Camera, C05_MouseDragIsFrameRateIndependent)
{
    OrbitSettings settings = MakeSettings({ 0.0f, 0.0f, 0.0f }, 10.0f);
    settings.mouse_sensitivity = 0.25f;
    settings.max_mouse_speed = 360.0f;
    OrbitCamera at_60_fps(settings);
    OrbitCamera at_30_fps(settings);
    InputSnapshot input;
    input.orbit_drag = true;

    input.mouse_delta = { 2.0f, 0.0f };
    for (int frame = 0; frame < 60; ++frame)
    {
        at_60_fps.Update(input, 1.0f / 60.0f);
    }
    input.mouse_delta = { 4.0f, 0.0f };
    for (int frame = 0; frame < 30; ++frame)
    {
        at_30_fps.Update(input, 1.0f / 30.0f);
    }
    EXPECT_NEAR(at_60_fps.GetYaw(), 30.0f, kAngleTolerance);
    EXPECT_NEAR(at_30_fps.GetYaw(), 30.0f, kAngleTolerance);
    EXPECT_NEAR(at_60_fps.GetPitch(), 0.0f, kAngleTolerance);
    ExpectPosition(at_60_fps, 5.0f, 0.0f, 8.6603f);
    ExpectPosition(at_30_fps, 5.0f, 0.0f, 8.6603f);
}

TEST(Camera, CAM06_ManagerCanReplaceController)
{
    OrbitCamera orbit(MakeSettings({ 0.0f, 0.0f, 0.0f }, 10.0f));
    FixedCamera fixed;
    CameraManager manager;
    Launcher launcher;
    launcher.SetAim(20.0f, 30.0f);

    manager.Register(CameraManager::kOrbit, &orbit);
    manager.Register(CameraManager::kFree, &fixed);

    manager.SetActive(CameraManager::kOrbit);
    EXPECT_NEAR(manager.GetCamera().position.z, 10.0f, kPositionTolerance);
    manager.SetActive(CameraManager::kFree);

    const Vector3 position = manager.GetCamera().position;
    const cyclone::Vector3 aim = launcher.GetShotSettings().direction;
    EXPECT_FLOAT_EQ(position.x, 5.0f);
    EXPECT_FLOAT_EQ(position.y, 2.0f);
    EXPECT_FLOAT_EQ(position.z, 5.0f);
    EXPECT_NEAR(aim.x, 0.8138f, 1e-4f);
    EXPECT_NEAR(aim.y, 0.5f, 1e-4f);
    EXPECT_NEAR(aim.z, 0.2962f, 1e-4f);
}