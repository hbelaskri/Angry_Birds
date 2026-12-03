#include "pch.h"

#include "Launcher.h"

#include <algorithm>
#include <cmath>

#include "raylib.h"

namespace
{

   
    constexpr Vector3 kOrigin = { -8.0f, 1.0f, 0.0f };
    constexpr Vector2 kAzimuthLimits = { -30.0f, 30.0f };
    constexpr Vector2 kElevationLimits = { 5.0f, 55.0f };
    constexpr Vector2 kSpeedLimits = { 8.0f, 22.0f };

 
    constexpr float kStartAzimuth = 0.0f;
    constexpr float kStartElevation = 30.0f;
    constexpr float kStartSpeed = 16.0f;  
    constexpr float kAimRate = 45.0f;     
    constexpr float kSpeedRate = 6.0f;  

}  

Launcher::Launcher()
{
    Reset();
}

void Launcher::Aim(const InputSnapshot& _input, float _dt)
{
    ApplyAimKeys(_input, _dt);
    ApplySpeedKeys(_input, _dt);
    ApplyKindKeys(_input);
}

ShotSettings Launcher::GetShotSettings() const
{
    ShotSettings shot;

    shot.origin = cyclone::Vector3(kOrigin.x, kOrigin.y, kOrigin.z);
    shot.direction = ComputeDirection();
    shot.speed = m_speed;
    shot.projectile_kind = m_projectile_kind;
    return shot;
}

void Launcher::Reset()
{
    SetAim(kStartAzimuth, kStartElevation);
    SetSpeed(kStartSpeed);
    m_projectile_kind = ProjectileKind::kStandard;
}

void Launcher::SetAim(float _azimuth, float _elevation)
{
    m_azimuth = std::clamp(_azimuth, kAzimuthLimits.x, kAzimuthLimits.y);
    m_elevation = std::clamp(_elevation, kElevationLimits.x,
        kElevationLimits.y);
}

void Launcher::SetSpeed(float _speed)
{
    m_speed = std::clamp(_speed, kSpeedLimits.x, kSpeedLimits.y);
}

float Launcher::GetAzimuth() const
{
    return m_azimuth;
}

float Launcher::GetElevation() const
{
    return m_elevation;
}

float Launcher::GetSpeed() const
{
    return m_speed;
}


void Launcher::ApplyAimKeys(const InputSnapshot& _input, float _dt)
{
    const float step = kAimRate * _dt;
    const float azimuth_axis = _input.GetAxis(InputSnapshot::kAimRight,
        InputSnapshot::kAimLeft);
    const float elevation_axis = _input.GetAxis(InputSnapshot::kAimUp,
        InputSnapshot::kAimDown);

    SetAim(m_azimuth + azimuth_axis * step,
        m_elevation + elevation_axis * step);
}


void Launcher::ApplySpeedKeys(const InputSnapshot& _input, float _dt)
{
    const float axis = _input.GetAxis(InputSnapshot::kSpeedUp,
        InputSnapshot::kSpeedDown);

    SetSpeed(m_speed + axis * kSpeedRate * _dt);
}


void Launcher::ApplyKindKeys(const InputSnapshot& _input)
{
    if (_input.pressed[InputSnapshot::kSelectStandard])
    {
        m_projectile_kind = ProjectileKind::kStandard;
    }
    if (_input.pressed[InputSnapshot::kSelectHeavy])
    {
        m_projectile_kind = ProjectileKind::kHeavy;
    }
}


cyclone::Vector3 Launcher::ComputeDirection() const
{
    const float azimuth = m_azimuth * DEG2RAD;
    const float elevation = m_elevation * DEG2RAD;
    const float flat = std::cos(elevation);

    return cyclone::Vector3(flat * std::cos(azimuth), std::sin(elevation),
        flat * std::sin(azimuth));
}