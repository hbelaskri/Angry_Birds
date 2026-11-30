#ifndef SIEGELAB_LIBRARY_ORBIT_CAMERA_H_
#define SIEGELAB_LIBRARY_ORBIT_CAMERA_H_

#include "Camera_Controller.h"
#include "Input_Snapshot.h"
#include "raylib.h"

struct OrbitSettings
{
	::Vector3 target = { 2.0f, 1.5f, 0.0f }; 
	float distance = 12.0f;
	float yaw = 0.0f;                 
	float pitch = 20.0f;              
	float angular_speed = 90.0f;      
	float mouse_sensitivity = 0.25f;   
	float max_mouse_speed = 360.0f;   
	float zoom_step = 1.0f;          
	float min_pitch = 5.0f;
	float max_pitch = 80.0f;
	float min_distance = 4.0f;
	float max_distance = 25.0f;
	float field_of_view = 45.0f;
};

class OrbitCamera : public ICameraController
{
public:
	explicit OrbitCamera(const OrbitSettings& _settings);

	void     Update(const InputSnapshot& _input, float _dt) override;
	Camera3D GetCamera() const override;
	void     Reset() override;

	void     SetAngles(float _yaw, float _pitch);
	void     SetDistance(float _distance);
	float    GetYaw() const;
	float    GetPitch() const;
	float    GetDistance() const;

private:
	void      ApplyMouseDrag(const InputSnapshot& _input, float _dt);
	void      ApplyKeyboard(const InputSnapshot& _input, float _dt);
	void      ApplyZoom(const InputSnapshot& _input);
	float     LimitMouseStep(float _degrees, float _dt) const;
	::Vector3 ComputePosition() const;

	OrbitSettings m_settings;
	float         m_yaw = 0.0f;
	float         m_pitch = 0.0f;
	float         m_distance = 0.0f;
};

#endif