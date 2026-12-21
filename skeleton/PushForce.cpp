#include "PushForce.h"

PushForce::PushForce(Vector3D Direction, float K, float Dur)
    : direction(Direction), k(K), dur(Dur) {
    direction.normalize();
}

void PushForce::update(double dt) {
    t += dt;
}

void PushForce::updateForce(Particle* p, double dt) {
    if (active && t < dur) {
        p->addForce(direction * k);
    }
}