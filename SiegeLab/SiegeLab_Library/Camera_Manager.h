#ifndef SIEGELAB_LIBRARY_CAMERA_MANAGER_H_
#define SIEGELAB_LIBRARY_CAMERA_MANAGER_H_

#include <array>

#include "Camera_Controller.h"
#include "Input_Snapshot.h"
#include "raylib.h"

class CameraManager
{
public:
    enum CameraType
    {
        kOrbit = 0,
        kFree, 
        kCameraCount
    };

    void     Register(CameraType _type, ICameraController* _controller);
    void     SetActive(CameraType _type);
    void     Update(const InputSnapshot& _input, float _dt);
    Camera3D GetCamera() const;
    void     Reset();

private:
    ICameraController* GetActive() const;

    std::array<ICameraController*, kCameraCount> m_cameras = {};
    CameraType                                   m_active = kOrbit;
};

#endif  