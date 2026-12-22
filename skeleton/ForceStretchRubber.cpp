#include "ForceStretchRubber.h"

ForceStretchRubber::ForceStretchRubber(double k, double resting_length, Particle* other): SpringForceGenerator(k, resting_length, other){
}

void ForceStretchRubber::updateForce(Particle* particle, double dt)
{
    if (active)
    {
        Vector3 relative_pos_vector = _other->getPosition() - particle->getPosition();
        const float length = relative_pos_vector.normalize();
        if (length > _resting_length)
        {
            float delta_x = length - _resting_length;
            Vector3 force = relative_pos_vector * delta_x * _k;
            particle->addForce(force);
        }
    }
}