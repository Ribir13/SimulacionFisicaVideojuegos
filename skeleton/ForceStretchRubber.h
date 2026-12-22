#pragma once

#include "SpringForceGenerator.h"

class ForceStretchRubber : public SpringForceGenerator
{
public:
    ForceStretchRubber(double k, double resting_length, Particle* other);
    virtual ~ForceStretchRubber() {}

    virtual void updateForce(Particle* particle, double dt) override;
};