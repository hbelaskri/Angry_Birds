#include "pch.h"

#include "Camera_Manager.h"

void CameraManager::Register(CameraType _type, ICameraController* _controller)
{
    m_cameras[_type] = _controller;
}

void CameraManager::SetActive(CameraType _type)
{
    m_active = _type;
}

void CameraManager::Update(const InputSnapshot& _input, float _dt)
{
    ICameraController* active = GetActive();
    if (active != nullptr)
    {
        active->Update(_input, _dt);
    }
}

Camera3D CameraManager::GetCamera() const
{
    const ICameraController* active = GetActive();
    if (active != nullptr)
    {
        return active->GetCamera();
    }
    Camera3D fallback = {};
    fallback.position = Vector3{ 0.0f, 5.0f, 15.0f };
    fallback.up = Vector3{ 0.0f, 1.0f, 0.0f };
    fallback.fovy = 45.0f;
    fallback.projection = CAMERA_PERSPECTIVE;
    return fallback;
}

void CameraManager::Reset()
{
    ICameraController* active = GetActive();
    if (active != nullptr)
    {
        active->Reset();
    }
}

ICameraController* CameraManager::GetActive() const
{
    return m_cameras[m_active];
}