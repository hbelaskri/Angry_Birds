#include "pch.h"

#include "Orbit_Camera.h"

#include <algorithm>
#include <cmath>

OrbitCamera::OrbitCamera(const OrbitSettings& _settings)
    : m_settings(_settings)
{
    Reset();
}

void OrbitCamera::Update(const InputSnapshot& _input, float _dt)
{
    ApplyMouseDrag(_input, _dt);
    ApplyKeyboard(_input, _dt);
    ApplyZoom(_input);
}

Camera3D OrbitCamera::GetCamera() const
{
    Camera3D camera = {};

    camera.position = ComputePosition();
    camera.target = m_settings.target;
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = m_settings.field_of_view;
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}

void OrbitCamera::Reset()
{
    SetAngles(m_settings.yaw, m_settings.pitch);
    SetDistance(m_settings.distance);
}

void OrbitCamera::SetAngles(float _yaw, float _pitch)
{
    const Vector2 limits = m_settings.pitch_limits;

    m_yaw = _yaw;
    m_pitch = std::clamp(_pitch, limits.x, limits.y);
}

void OrbitCamera::SetDistance(float _distance)
{
    const Vector2 limits = m_settings.distance_limits;

    m_distance = std::clamp(_distance, limits.x, limits.y);
}

float OrbitCamera::GetYaw() const
{
    return m_yaw;
}

float OrbitCamera::GetPitch() const
{
    return m_pitch;
}

float OrbitCamera::GetDistance() const
{
    return m_distance;
}

void OrbitCamera::ApplyMouseDrag(const InputSnapshot& _input, float _dt)
{
    if (!_input.orbit_drag)
    {
        return;
    }
    const float sensitivity = m_settings.mouse_sensitivity;
    const float yaw_step = _input.mouse_delta.x * sensitivity;
    const float pitch_step = -_input.mouse_delta.y * sensitivity;

    SetAngles(m_yaw + LimitMouseStep(yaw_step, _dt),
        m_pitch + LimitMouseStep(pitch_step, _dt));
}

void OrbitCamera::ApplyKeyboard(const InputSnapshot& _input, float _dt)
{
    const float step = m_settings.angular_speed * _dt;
    const float yaw_axis = _input.GetAxis(InputSnapshot::kCameraRight,
        InputSnapshot::kCameraLeft);
    const float pitch_axis = _input.GetAxis(InputSnapshot::kCameraUp,
        InputSnapshot::kCameraDown);

    SetAngles(m_yaw + yaw_axis * step, m_pitch + pitch_axis * step);
}

void OrbitCamera::ApplyZoom(const InputSnapshot& _input)
{
    SetDistance(m_distance - _input.mouse_wheel * m_settings.zoom_step);
}

float OrbitCamera::LimitMouseStep(float _degrees, float _dt) const
{
    if (m_settings.max_mouse_speed <= 0.0f)
    {
        return _degrees;
    }
    const float limit = m_settings.max_mouse_speed * _dt;
    return std::clamp(_degrees, -limit, limit);
}

Vector3 OrbitCamera::ComputePosition() const
{
    const float yaw = m_yaw * DEG2RAD;
    const float pitch = m_pitch * DEG2RAD;
    const float flat = m_distance * std::cos(pitch);
    const Vector3& target = m_settings.target;

    return Vector3{ target.x + flat * std::sin(yaw),
                   target.y + m_distance * std::sin(pitch),
                   target.z + flat * std::cos(yaw) };
}