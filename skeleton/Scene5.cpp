#include "Scene5.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>
#include <algorithm>

void Scene5::init() {
    gPhysicsTimeAccumulator = 0.0;
    m_ps = new ParticleSystem();

    useEuler = true;

    gen = m_ps->addGen(0.01f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(-90.0f, 20.0f, -90.0f), 1000000.0f, ParticleGenerator::POINT, 0.0f, 0.0f, 4.0f);
    gen->custom(Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    gen->setMaxParticles(1);
    gen->setIntegrator(ParticleGenerator::EULER);

    spring = m_ps->addAnchoredSpringGen(50.0, 20.0, Vector3D(-90.0f, 40.0f, -90.0f));
    m_ps->addGravGenToAll(50.0f);
}

void Scene5::update(double dt)
{
    // Lógica/Integración del alumno (por ejemplo, movimiento simple)
    //m_transform.p.y -= static_cast<float>(9.8 * dt);
    gPhysicsTimeAccumulator += dt;

    while (gPhysicsTimeAccumulator >= gFixedTimestep)
    {
        if (m_ps != nullptr) {
            m_ps->update(gFixedTimestep);
        }
        gPhysicsTimeAccumulator -= gFixedTimestep;
    }
}

void Scene5::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('m'):
        m_ps->toogleForces();
        active = !active;
        break;
    case('p'): //empujon
        m_ps->addPushForceToAll(Vector3D(1.0f, 0.0f, 0.0f), 500.0f, 0.2f);
        break;
        //AUMETNAR Y DISMINUIR K
    case('+'):
        spring->increaseK(20.0);
        break;

    case('-'):
        spring->decreaseK(20.0);
        break;
    case('i'):
        useEuler = !useEuler;
        gen->setIntegrator(useEuler ? ParticleGenerator::EULER : ParticleGenerator::SEMI_EULER);
        break;
    }
}

void Scene5::cleanup() {
    delete m_ps;
    m_ps = nullptr;
    gen = nullptr;
    spring = nullptr;
}
