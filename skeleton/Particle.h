#pragma once

#include "Vector3D.h"
#include "PxPhysics.h"
#include "RenderUtils.hpp"

class ForceGenerator;

class Particle
{
public:
	enum ParticleShape {
		Sphere, Square, Plane
	};
	Particle(float Mass, Vector3D Pos, Vector3D Vel, Vector3D Acc, float Damp, float Time = 5,
		ParticleShape ps = ParticleShape::Sphere, Vector4 Color = Vector4(1.0f, 1.0f, 1.0f, 1.0f), float Scale = 2.0f);
	~Particle();

	void integrateEuler(double t);
	void integrateSemiEuler(double t);
	void integrateVerlet(double t);

	bool isDead();
	void update(double dt);

	void addForce(Vector3D force);
	void resetForce();

	void addForceGenerator(ForceGenerator* fg);
	void removeForceGenerator(ForceGenerator* fg);

	void custom(ParticleShape ps, Vector4 Color, float Scale = 2.0f);

	Vector3D getPosition() { return Vector3D(pose.p); }
	Vector3D getVelocity() { return vel; }
	float getMass() { return mass; }
	void setMass(float m) { mass = m; }

	void updateScale();

protected:
	float mass;
	Vector3D acc;
	Vector3D vel;
	physx::PxTransform pose;
	RenderItem* renderItem;

	Vector3D prevPos;
	bool pp = false;

	float damp;

	float timeToLive;

	float iniScale;
	float iniTimeToLive;

	std::vector<ForceGenerator*> forceGens;
};

