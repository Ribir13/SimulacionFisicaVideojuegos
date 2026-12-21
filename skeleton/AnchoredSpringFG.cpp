#include "AnchoredSpringFG.h"

AnchoredSpringFG::AnchoredSpringFG(double k, double resting, const Vector3D& anchor_pos)
    : SpringForceGenerator(k, resting,new Particle(1.0f, anchor_pos, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1.0f,
        100000.0f, Particle::ParticleShape::Square, Vector4(1.0f, 1.0f, 1.0f, 1.0f), 1.0f)) {
}

AnchoredSpringFG::~AnchoredSpringFG() {
    delete _other;
}
