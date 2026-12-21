#include "SpringForceGenerator.h"

SpringForceGenerator::SpringForceGenerator(double k, double resting_length, Particle* other) {
	_k = k;
	_resting_length = resting_length;
	_other = other;
}

void SpringForceGenerator::updateForce(Particle* particle, double dt) {
	if (!active) return;
	// Particle is the particle to apply the force
	Vector3 relative_pos_vector = _other->getPosition() - particle->getPosition();
	Vector3 force;

	// normalize: Normalize the relative_pos_vector and returns its length.
	const float length = relative_pos_vector.normalize();
	const float delta_x = length - _resting_length;

	force = relative_pos_vector * delta_x * _k;

	particle->addForce(force);
}

void SpringForceGenerator::increaseK(float a) {
	_k += a;
}

void SpringForceGenerator::decreaseK(float a) {
	_k = (std::max)(1.0, _k - a);
}