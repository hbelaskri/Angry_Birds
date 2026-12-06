#ifndef SIEGELAB_LIBRARY_OBSTACLE_SNAPSHOT_H_
#define SIEGELAB_LIBRARY_OBSTACLE_SNAPSHOT_H_

#include <cyclone/core.h>

struct ObstacleSnapshot
{
	cyclone::Vector3    half_size;   
	cyclone::Vector3    position;     
	cyclone::Quaternion orientation; 
};

#endif 