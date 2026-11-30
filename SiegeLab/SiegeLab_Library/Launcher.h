#ifndef SIEGELAB_LIBRARY_LAUNCHER_H_
#define SIEGELAB_LIBRARY_LAUNCHER_H_

#include <cyclone/core.h>

#include "Input_Snapshot.h"
#include "Shot_Settings.h"

class Launcher
{
public:
	Launcher();

	void         Aim(const InputSnapshot& _input, float _dt);
	ShotSettings GetShotSettings() const;
	void         Reset();

	void         SetAim(float _azimuth, float _elevation);
	void         SetSpeed(float _speed);
	float        GetAzimuth() const;
	float        GetElevation() const;
	float        GetSpeed() const;

private:
	void             ApplyAimKeys(const InputSnapshot& _input, float _dt);
	void             ApplySpeedKeys(const InputSnapshot& _input, float _dt);
	void             ApplyKindKeys(const InputSnapshot& _input);
	cyclone::Vector3 ComputeDirection() const;

	float          m_azimuth = 0.0f;   
	float          m_elevation = 0.0f;
	float          m_speed = 0.0f;    
	ProjectileKind m_projectile_kind = ProjectileKind::kStandard;
};

#endif 
