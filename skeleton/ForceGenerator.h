#pragma once
#include "Particle.h"

class ForceGenerator
{
public:
	ForceGenerator() {};
	virtual ~ForceGenerator() = default;
	virtual void updateForce(Particle* p, double dt) = 0;
	virtual void update(double dt) {};
	virtual bool isFinished() { return false; }

	void setActive(bool c) { active = c; };
	bool getActive() { return active; };

protected:
	bool active = true;
};

