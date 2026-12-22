#include "Scene5.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>
#include <algorithm>

void Scene5::init() {
    gPhysicsTimeAccumulator = 0.0;
    m_ps = new ParticleSystem();

    useEuler = true;

    gen = m_ps->addGen(1.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(-90.0f, 20.0f, -90.0f), 1000000.0f, ParticleGenerator::POINT, 0.0f, 0.0f, 4.0f);
    gen->setMaxParticles(0);
    gen->setIntegrator(ParticleGenerator::EULER);

    p = new Particle(4.0f, Vector3D(-90.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.98f,
        1000000.0f, Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    gen->addParticle(p);

    spring = new AnchoredSpringFG(50.0, 20.0, Vector3D(-90.0f, 40.0f, -90.0f));
    p->addForceGenerator(spring);

    forceGens.push_back(new ForceGravity(50.0f));
    m_ps->addForce(forceGens.back());
}

void Scene5::update(double dt)
{
    // Lógica/Integración del alumno (por ejemplo, movimiento simple)
    //m_transform.p.y -= static_cast<float>(9.8 * dt);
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
        if (m_ps != nullptr) {
            m_ps->update(gFixedTimestep);
        }
        gPhysicsTimeAccumulator -= gFixedTimestep;
    }
}

void Scene5::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('m'):
        for (auto* fg : forceGens) {
            fg->setActive(!fg->getActive());
        }
        spring->setActive(!spring->getActive());
        break;
    case('p'): //empujon
        forceGens.push_back(new PushForce(Vector3D(1.0f, 0.0f, 0.0f), 500.0f, 0.2f));
        m_ps->addForce(forceGens.back());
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
    for (auto* fg : forceGens) {
        delete fg;
    }
    forceGens.clear();
    delete spring;
    p = nullptr;
}
