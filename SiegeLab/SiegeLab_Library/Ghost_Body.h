#ifndef SIEGELAB_LIBRARY_GHOST_BODY_H_
#define SIEGELAB_LIBRARY_GHOST_BODY_H_

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/core.h>

struct GhostLaunch
{
	cyclone::Vector3 start;
	cyclone::Vector3 velocity;
	cyclone::Vector3 acceleration = cyclone::Vector3(0.0f, -9.81f, 0.0f);
	cyclone::real    radius = 0.28f;
	cyclone::real    mass = 1.0f;
	cyclone::real    damping = 0.98f; 
};

class GhostBody
{
public:
	explicit GhostBody(const GhostLaunch& _launch);
	GhostBody(const GhostBody&) = delete;
	GhostBody& operator=(const GhostBody&) = delete;

	void                           Step(cyclone::real _dt);
	cyclone::Vector3               GetPosition() const;
	const cyclone::CollisionSphere& GetSphere() const;

private:
	cyclone::RigidBody       m_body{};
	cyclone::CollisionSphere m_sphere{};
};

#endif 