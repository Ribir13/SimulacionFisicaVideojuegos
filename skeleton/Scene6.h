#pragma once

#include "Scene.h"
#include "vector"

class Scene6 : public Scene
{
public:
	explicit Scene6(std::string name) : Scene(std::move(name)) {}

	void init() override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& camera) override;
	void cleanup() override;

private:
	ParticleSystem* m_ps = nullptr;
	// Global variables for physics timing. We use a fixed timestep for physics simulation, and accumulate time to determine when to step the physics simulation.
	double gPhysicsTimeAccumulator = 0.0;
	const double gFixedTimestep = 1.0 / 60.0;

	Particle* p1 = nullptr;
	Particle* p2 = nullptr;
	SpringForceGenerator* f1 = nullptr;
	SpringForceGenerator* f2 = nullptr;
	
	//para comparar
	Particle* p3 = nullptr;
	Particle* p4 = nullptr;
	SpringForceGenerator* f3 = nullptr;
	SpringForceGenerator* f4 = nullptr;

	bool active = true;

	std::vector<ForceGenerator*> forceGens;
};

