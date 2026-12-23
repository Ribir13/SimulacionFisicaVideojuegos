#include "BuoyancyForceGenerator.h"
#include "Particle.h"

BuoyancyForceGenerator::BuoyancyForceGenerator(float h, float V, float d): _height(h), _volume(V), _liquid_density(d) {
    _liquid_particle = new Particle(1.0f, Vector3D(-90.0f, 10.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1.0f,
        1000000.0f, Particle::ParticleShape::Plane, Vector4(0.0f, 0.3f, 1.0f, 1.0f), 10.0f);
}

BuoyancyForceGenerator::~BuoyancyForceGenerator() {
    delete _liquid_particle;
}

void BuoyancyForceGenerator::updateForce(Particle* p, double dt) {
    if (active){
        float h = p->getPosition().y;
        float h0 = _liquid_particle->getPosition().y;

        Vector3 f(0, 0, 0);
        float immersed = 0.0;
        if (h - h0 > _height * 0.5) {
            immersed = 0.0;
        }
        else if (h0 - h > _height * 0.5) {
            // Totally immersed
            immersed = 1.0;
        }
        else {
            immersed = (h0 - h) / _height + 0.5;
        }

        f.y = _liquid_density * _volume * immersed * 9.8;

        p->addForce(f);
    }
}