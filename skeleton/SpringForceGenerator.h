#pragma once

#include "ForceGenerator.h"

class SpringForceGenerator :
    public ForceGenerator
{
public:
    SpringForceGenerator(double k, double resting_length, Particle* other);

    virtual void updateForce(Particle* particle, double dt) override;
    inline void setK(double k) { _k = k; }
    virtual ~SpringForceGenerator() {}

    void increaseK(float a);
    void decreaseK(float a);

protected:
    double _k; // Elastic Coeff.
    double _resting_length;
    Particle* _other;
};
