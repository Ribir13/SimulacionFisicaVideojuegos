#include "Scene5.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>
#include <algorithm>

void Scene5::init() {
    gPhysicsTimeAccumulator = 0.0;
    m_ps = new ParticleSystem();

    k = 50.0;
    forceTime = 0.0;
    useEuler = true;
    anchor = new Particle(1.0f, Vector3D(-90.0f, 40.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1.0f, 100000.0f,
        Particle::ParticleShape::Square, Vector4(1.0f, 1.0f, 1.0f, 1.0f), 1.0f);
    p = new Particle(1.0f, Vector3D(-90.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), 
        Vector3D(0.0f, 0.0f, 0.0f), 0.8f, 1000000.0f,Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));

    spring = new SpringForceGenerator(k, 20.0, anchor);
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
        p->resetForce();
        if (active) {
            spring->updateForce(p, gFixedTimestep);
            p->addForce(Vector3D(0.0f, -9.8f * p->getMass(), 0.0f));
            if (forceTime > 0.0) {
                p->addForce(Vector3D(300.0f, 0.0f, 0.0f));
                forceTime -= gFixedTimestep;
            }
        }
        if (useEuler) {
            p->integrateEuler(gFixedTimestep);
        }
        else {
            p->integrateSemiEuler(gFixedTimestep);
        }
        gPhysicsTimeAccumulator -= gFixedTimestep;
    }
}

void Scene5::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('p'):
        if (active)
            m_ps->addExplGenToAll(Vector3D(-90.0f, 10.0f, -90.0f), 500.0f, 10000.0f, 0.4f);
        break;
    case('m'):
        m_ps->toogleForces();
        active = !active;
        break;
    case('f'): //empujon
        forceTime = 0.3;
        break;
        //AUMETNAR Y DISMINUIR K
    case('+'):
        k += 50.0;
        spring->setK(k);
        break;
    case('-'):
        k = (std::max)(1.0, k - 50.0);
        spring->setK(k);
        break;
    case('i'):
        useEuler = !useEuler;
        break;
    }
}


void Scene5::cleanup() {
    delete m_ps;
    m_ps = nullptr;
    delete spring; 
    spring = nullptr;
    delete p;      
    p = nullptr;
    delete anchor; 
    anchor = nullptr;
}
