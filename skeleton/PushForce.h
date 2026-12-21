#pragma once
#include "ForceGenerator.h"

class PushForce : public ForceGenerator {
public:
    PushForce(Vector3D Direction, float K, float Dur);

    void updateForce(Particle* p, double dt) override;
    void update(double dt) override;
    bool isFinished() override { return t >= dur; };

private:
    Vector3D direction;
    float k, dur;
    double t = 0.0;
};