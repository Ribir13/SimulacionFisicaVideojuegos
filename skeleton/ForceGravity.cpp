#include "ForceGravity.h"

ForceGravity::ForceGravity(float Gr): gr(Gr) {

}

void ForceGravity::updateForce(Particle* p, double dt) {
    if (active) {
        p->addForce(Vector3D(0.0f, gr * p->getMass(), 0.0f));
    }
}