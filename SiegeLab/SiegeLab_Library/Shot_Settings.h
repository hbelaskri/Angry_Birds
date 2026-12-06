#ifndef SIEGELAB_LIBRARY_SHOT_SETTINGS_H_
#define SIEGELAB_LIBRARY_SHOT_SETTINGS_H_

#include <cyclone/core.h>

enum class ProjectileKind
{
	kStandard,  
	kHeavy,    
};


struct ShotSettings
{
	cyclone::Vector3 origin;    
	cyclone::Vector3 direction;
	cyclone::real    speed = 0;                            
	ProjectileKind   projectile_kind = ProjectileKind::kStandard;
};

#endif  
