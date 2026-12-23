#pragma once

#include "ForceGenerator.h"
#include "core.hpp"

class BuoyancyForceGenerator : public ForceGenerator {
public:
    BuoyancyForceGenerator(float h, float V, float d);
    virtual ~BuoyancyForceGenerator();

    virtual void updateForce(Particle* p, double dt) override;

    void setVolume(float v) { _volume = v; } // lo usa Scene7
    float getVolume() const { return _volume; }

protected:
    float _height;
    float _volume;
    float _liquid_density;
    float _gravity = 9.8;

    Particle* _liquid_particle; // For representation
};