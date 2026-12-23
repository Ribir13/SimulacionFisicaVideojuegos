#pragma once

#include "ParticleGenerator.h"
#include "ForceGenerator.h"
#include "PushForce.h"
#include "ForceGravity.h"
#include "ForceWind.h"
#include "ForceTornado.h"
#include "ForceExplosion.h"
#include "SpringForceGenerator.h"
#include "AnchoredSpringFG.h"
#include "ForceStretchRubber.h"
#include "BuoyancyForceGenerator.h"

class ParticleSystem
{
public:
	ParticleSystem();
	~ParticleSystem();

	void update(double dt);

	ParticleGenerator* addGen(float SpawnTime, Vector3D Vel, Vector3D Pos, float LifeTime,
		ParticleGenerator::TYPE type = ParticleGenerator::POINT, float Spread = 5.3f, float Radius = 1.0f, float Mass = 1.0f);

	void addForce(ForceGenerator* fg);
	void removeForce(ForceGenerator* fg);
	const std::vector<ForceGenerator*>& getForces() const { return forceGens; }

	void toogleForces();

private:
	std::vector<ParticleGenerator*> partGens;
	std::vector<ForceGenerator*> forceGens;
};

