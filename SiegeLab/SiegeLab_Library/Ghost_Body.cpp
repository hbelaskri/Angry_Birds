#include "pch.h"

#include "Ghost_Body.h"

GhostBody::GhostBody(const GhostLaunch& _launch)
{
	m_body.setMass(_launch.mass);
	m_body.setDamping(_launch.damping, 1.0f);
	m_body.setAcceleration(_launch.acceleration);
	m_body.setPosition(_launch.start);
	m_body.setOrientation(cyclone::Quaternion());
	m_body.setVelocity(_launch.velocity);
	m_body.setRotation(cyclone::Vector3(0.0f, 0.0f, 0.0f));
	m_body.clearAccumulators();
	m_body.setCanSleep(false);
	m_body.setAwake(true);
	m_body.calculateDerivedData();

	m_sphere.body = &m_body;
	m_sphere.radius = _launch.radius;
	m_sphere.calculateInternals();
}

void GhostBody::Step(cyclone::real _dt)
{
	m_body.integrate(_dt);
	m_sphere.calculateInternals();
}

cyclone::Vector3 GhostBody::GetPosition() const
{
	return m_body.getPosition();
}

const cyclone::CollisionSphere& GhostBody::GetSphere() const
{
	return m_sphere;
}