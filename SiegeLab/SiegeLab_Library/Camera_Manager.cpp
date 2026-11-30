#include "pch.h"

#include "Camera_Manager.h"

void CameraManager::SetActive(ICameraController* _controller)
{
    m_active = _controller;
}

bool CameraManager::HasActive() const
{
    return m_active != nullptr;
}

void CameraManager::Update(const InputSnapshot& _input, float _dt)
{
    if (m_active != nullptr)
    {
        m_active->Update(_input, _dt);
    }
}

Camera3D CameraManager::GetCamera() const
{
    if (m_active != nullptr)
    {
        return m_active->GetCamera();
    }
    Camera3D fallback = {};
    fallback.position = ::Vector3{ 0.0f, 5.0f, 15.0f };
    fallback.up = ::Vector3{ 0.0f, 1.0f, 0.0f };
    fallback.fovy = 45.0f;
    fallback.projection = CAMERA_PERSPECTIVE;
    return fallback;
}

void CameraManager::Reset()
{
    if (m_active != nullptr)
    {
        m_active->Reset();
    }
}