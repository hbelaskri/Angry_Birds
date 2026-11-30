#include "pch.h"

#include "Launcher.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float kOriginX = -8.0f;
    constexpr float kOriginY = 1.0f;
    constexpr float kOriginZ = 0.0f;
    constexpr float kMinAzimuth = -30.0f;
    constexpr float kMaxAzimuth = 30.0f;
    constexpr float kMinElevation = 5.0f;
    constexpr float kMaxElevation = 55.0f;
    constexpr float kMinSpeed = 8.0f;
    constexpr float kMaxSpeed = 22.0f;

    constexpr float kStartAzimuth = 0.0f;
    constexpr float kStartElevation = 30.0f;
    constexpr float kStartSpeed = 16.0f;  
    constexpr float kAimRate = 45.0f;      
    constexpr float kSpeedRate = 6.0f;   

    constexpr float kDegreesToRadians = 3.14159265358979f / 180.0f;

    float Axis(bool _positive, bool _negative)
    {
        return (_positive ? 1.0f : 0.0f) - (_negative ? 1.0f : 0.0f);
    }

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

    shot.origin = cyclone::Vector3(kOriginX, kOriginY, kOriginZ);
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
    m_azimuth = std::clamp(_azimuth, kMinAzimuth, kMaxAzimuth);
    m_elevation = std::clamp(_elevation, kMinElevation, kMaxElevation);
}

void Launcher::SetSpeed(float _speed)
{
    m_speed = std::clamp(_speed, kMinSpeed, kMaxSpeed);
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
    const float azimuth_axis = Axis(_input.held[InputSnapshot::kAimRight],
        _input.held[InputSnapshot::kAimLeft]);
    const float elevation_axis = Axis(_input.held[InputSnapshot::kAimUp],
        _input.held[InputSnapshot::kAimDown]);

    SetAim(m_azimuth + azimuth_axis * step,
        m_elevation + elevation_axis * step);
}

void Launcher::ApplySpeedKeys(const InputSnapshot& _input, float _dt)
{
    const float axis = Axis(_input.held[InputSnapshot::kSpeedUp],
        _input.held[InputSnapshot::kSpeedDown]);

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
    const float azimuth = m_azimuth * kDegreesToRadians;
    const float elevation = m_elevation * kDegreesToRadians;
    const float flat = std::cos(elevation);

    return cyclone::Vector3(flat * std::cos(azimuth), std::sin(elevation),
        flat * std::sin(azimuth));
}