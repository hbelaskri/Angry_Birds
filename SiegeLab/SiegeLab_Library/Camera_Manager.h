#ifndef SIEGELAB_LIBRARY_CAMERA_MANAGER_H_
#define SIEGELAB_LIBRARY_CAMERA_MANAGER_H_

#include "Camera_Controller.h"
#include "Input_Snapshot.h"
#include "raylib.h"


class CameraManager
{
public:
	void     SetActive(ICameraController* _controller);
	bool     HasActive() const;
	void     Update(const InputSnapshot& _input, float _dt);
	Camera3D GetCamera() const;
	void     Reset();

private:
	ICameraController* m_active = nullptr;
};

#endif 