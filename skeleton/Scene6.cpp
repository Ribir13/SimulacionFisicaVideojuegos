#include "Scene6.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>

void Scene6::init() {
    gPhysicsTimeAccumulator = 0.0;

    m_ps = new ParticleSystem();

    // p1 (roja), masa 1
    p1 = new Particle(1.0f, Vector3D(-100.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f, 1000000.0f,
        Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));

    // p2 (azul), masa 2
    p2 = new Particle(2.0f, Vector3D(-80.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f, 1000000.0f,
        Particle::ParticleShape::Sphere, Vector4(0.0f, 0.0f, 1.0f, 1.0f));

    // Distancia inicial 20, longitud en reposo 10: se atraen y oscilan
    f1 = new SpringForceGenerator(1.0, 10.0, p2); // actúa sobre p1
    f2 = new SpringForceGenerator(1.0, 10.0, p1); // actúa sobre p2
}

void Scene6::update(double dt)
{
    gPhysicsTimeAccumulator += dt;

    while (gPhysicsTimeAccumulator >= gFixedTimestep)
    {
        p1->resetForce();
        p2->resetForce();

        f1->updateForce(p1, gFixedTimestep);
        f2->updateForce(p2, gFixedTimestep);

        p1->integrateSemiEuler(gFixedTimestep);
        p2->integrateSemiEuler(gFixedTimestep);

        gPhysicsTimeAccumulator -= gFixedTimestep;
    }
}

void Scene6::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('p'):
        if (active)
            m_ps->addExplGenToAll(Vector3D(-90.0f, 10.0f, -90.0f), 500.0f, 10000.0f, 0.4f);
        break;
    case('m'):
        m_ps->toogleForces();
        active = !active;
        break;
    }
}

void Scene6::cleanup() {
    delete m_ps;
    m_ps = nullptr;

    delete f1; f1 = nullptr;
    delete f2; f2 = nullptr;
    delete p1; p1 = nullptr;
    delete p2; p2 = nullptr;
}