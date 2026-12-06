#include "pch.h"

#include "Input_Snapshot.h"
#include "Launcher.h"
#include "Orbit_Camera.h"
#include "Shot_Settings.h"

namespace
{

    constexpr float kDirectionTolerance = 1e-4f;
    constexpr float kValueTolerance = 1e-3f;

    Launcher MakeLauncher(float _azimuth, float _elevation)
    {
        Launcher launcher;
        launcher.SetAim(_azimuth, _elevation);
        return launcher;
    }

    cyclone::Vector3 DirectionOf(const Launcher& _launcher)
    {
        return _launcher.GetShotSettings().direction;
    }

    void ExpectDirection(const cyclone::Vector3& _direction, float _x, float _y,
        float _z)
    {
        EXPECT_NEAR(_direction.x, _x, kDirectionTolerance);
        EXPECT_NEAR(_direction.y, _y, kDirectionTolerance);
        EXPECT_NEAR(_direction.z, _z, kDirectionTolerance);
    }

}  

TEST(Launcher, L01_ZeroAzimuthHasNoZComponent)
{
    const Launcher launcher = MakeLauncher(0.0f, 30.0f);

    const cyclone::Vector3 direction = DirectionOf(launcher);
    ExpectDirection(direction, 0.8660f, 0.5f, 0.0f);
}

TEST(Launcher, L02_DirectionIsNormalized)
{
    const Launcher first = MakeLauncher(30.0f, 30.0f);
    const Launcher second = MakeLauncher(-30.0f, 45.0f);

    const cyclone::Vector3 first_direction = DirectionOf(first);
    const cyclone::Vector3 second_direction = DirectionOf(second);
    ExpectDirection(first_direction, 0.75f, 0.5f, 0.4330f);
    ExpectDirection(second_direction, 0.6124f, 0.7071f, -0.3536f);
    EXPECT_NEAR(first_direction.magnitude(), 1.0f, kDirectionTolerance);
    EXPECT_NEAR(second_direction.magnitude(), 1.0f, kDirectionTolerance);
}

TEST(Launcher, L03_ParametersAreClamped)
{
    Launcher launcher;

    launcher.SetAim(45.0f, -10.0f);
    launcher.SetSpeed(30.0f);
    EXPECT_NEAR(launcher.GetAzimuth(), 30.0f, kValueTolerance);
    EXPECT_NEAR(launcher.GetElevation(), 5.0f, kValueTolerance);
    EXPECT_NEAR(launcher.GetSpeed(), 22.0f, kValueTolerance);
}

TEST(Launcher, L04_AimIsIndependentFromCamera)
{
    const Launcher launcher = MakeLauncher(20.0f, 30.0f);
    OrbitCamera camera(OrbitSettings{});

    camera.SetAngles(0.0f, 20.0f);
    const cyclone::Vector3 before = DirectionOf(launcher);
    camera.SetAngles(120.0f, 20.0f);
    const cyclone::Vector3 after = DirectionOf(launcher);

    ExpectDirection(before, 0.8138f, 0.5f, 0.2962f);
    ExpectDirection(after, before.x, before.y, before.z);
}

TEST(Launcher, KindKeysUpdateShotSettings)
{
    Launcher launcher;
    InputSnapshot input;

    input.pressed[InputSnapshot::kSelectHeavy] = true;
    launcher.Aim(input, 1.0f / 60.0f);
    const ShotSettings heavy = launcher.GetShotSettings();

    input = InputSnapshot{};
    input.pressed[InputSnapshot::kSelectStandard] = true;
    launcher.Aim(input, 1.0f / 60.0f);
    const ShotSettings standard = launcher.GetShotSettings();

    EXPECT_EQ(heavy.projectile_kind, ProjectileKind::kHeavy);
    EXPECT_EQ(standard.projectile_kind, ProjectileKind::kStandard);
    EXPECT_NEAR(heavy.speed, 16.0f, kValueTolerance);
    EXPECT_NEAR(standard.speed, 16.0f, kValueTolerance);
    ExpectDirection(standard.direction, heavy.direction.x,
                     heavy.direction.y, heavy.direction.z);
}

TEST(Launcher, AimKeysUseDeltaTime)
{
    Launcher one_step = MakeLauncher(0.0f, 30.0f);
    Launcher two_steps = MakeLauncher(0.0f, 30.0f);
    InputSnapshot input;
    input.held[InputSnapshot::kAimRight] = true;
    input.held[InputSnapshot::kSpeedUp] = true;

    one_step.Aim(input, 0.5f);
    two_steps.Aim(input, 0.25f);
    two_steps.Aim(input, 0.25f);

    EXPECT_NEAR(one_step.GetAzimuth(), 22.5f, kValueTolerance);
    EXPECT_NEAR(two_steps.GetAzimuth(), 22.5f, kValueTolerance);
    EXPECT_NEAR(one_step.GetSpeed(), 19.0f, kValueTolerance);
    EXPECT_NEAR(two_steps.GetSpeed(), 19.0f, kValueTolerance);
}