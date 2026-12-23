#include "Scene7.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>

void Scene7::init() {
    gPhysicsTimeAccumulator = 0.0;

    m_ps = new ParticleSystem();

    mass = 50.0f;
    ParticleGenerator* gen = m_ps->addGen(1.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1000000.0f);
    gen->setMaxParticles(0);
    gen->setIntegrator(ParticleGenerator::SEMI_EULER);

    cube = new Particle(mass, Vector3D(-90.0f, 14.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f),
        0.85f, 1000000.0f, Particle::ParticleShape::Square, Vector4(1.0f, 0.0f, 0.0f, 1.0f), 1.0f);
    gen->addParticle(cube);

    buoyancy = new BuoyancyForceGenerator(2.0f, 1.0f, 1000.0f);
    cube->addForceGenerator(buoyancy);

    forceGens.push_back(new ForceGravity(-9.8f));
    m_ps->addForce(forceGens.back());
}
void Scene7::update(double dt)
{
    gPhysicsTimeAccumulator += dt;

    while (gPhysicsTimeAccumulator >= gFixedTimestep)
    {
        for (auto it = forceGens.begin(); it != forceGens.end();) {
            ForceGenerator* fg = *it;
            fg->update(gFixedTimestep);
            if (fg->isFinished()) {
                m_ps->removeForce(fg);
                delete fg;
                it = forceGens.erase(it);
            }
            else {
                ++it;
            }
        }
        m_ps->update(gFixedTimestep);
        gPhysicsTimeAccumulator -= gFixedTimestep;
    }
}

void Scene7::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('p'):
        if (active) {
            forceGens.push_back(new ForceExplosion(Vector3D(-90.0f, 10.0f, -90.0f), 500.0f, 10000.0f, 0.4f));
            m_ps->addForce(forceGens.back());
        }
        break;
    case('+'):
        mass += 100.0f;
        cube->setMass(mass);
        break;
    case('-'):
        if (mass > 100.0f) {
            mass -= 100.0f;
            cube->setMass(mass);
        }
        break;
    case('v'):
        buoyancy->setVolume(buoyancy->getVolume() + 0.1f);
        break;
    case('b'):
        if (buoyancy->getVolume() > 0.15f) {
            buoyancy->setVolume(buoyancy->getVolume() - 0.1f);
        }
        break;
    }
}

void Scene7::cleanup() {
    delete m_ps;
    m_ps = nullptr;
    for (auto* fg : forceGens) {
        delete fg;
    }
    forceGens.clear();
    delete buoyancy;
    buoyancy = nullptr;
    cube = nullptr;
}