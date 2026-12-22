#include "Scene6.h"
#include "Vector3D.h"
#include <vector>
#include <iostream>

void Scene6::init() {
    gPhysicsTimeAccumulator = 0.0;

    m_ps = new ParticleSystem();

    //PRIMERA GOMA
    p1 = new Particle(1.0f, Vector3D(-100.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f,
        1000000.0f, Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    p2 = new Particle(2.0f, Vector3D(-85.0f, 20.0f, -90.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f,
        1000000.0f, Particle::ParticleShape::Sphere, Vector4(0.0f, 0.0f, 1.0f, 1.0f));

    ParticleGenerator* gen = m_ps->addGen(1.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1000000.0f);
    gen->setMaxParticles(0);
    gen->setIntegrator(ParticleGenerator::SEMI_EULER);
    gen->addParticle(p1);
    gen->addParticle(p2);

    f1 = new SpringForceGenerator(1.0, 10.0, p2);
    f2 = new SpringForceGenerator(1.0, 10.0, p1);
    p1->addForceGenerator(f1);
    p2->addForceGenerator(f2);

    //SegUNDA GOMA
    p3 = new Particle(1.0f, Vector3D(-100.0f, 20.0f, -60.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f, 
        1000000.0f, Particle::ParticleShape::Sphere, Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    p4 = new Particle(2.0f, Vector3D(-80.0f, 20.0f, -60.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.85f, 
        1000000.0f, Particle::ParticleShape::Sphere, Vector4(0.0f, 0.0f, 1.0f, 1.0f));
    gen->addParticle(p3);
    gen->addParticle(p4);

    f3 = new ForceStretchRubber(1.0, 10.0, p4);
    f4 = new ForceStretchRubber(1.0, 10.0, p3);
    p3->addForceGenerator(f3);
    p4->addForceGenerator(f4);
}
void Scene6::update(double dt)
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

void Scene6::keyPress(unsigned char key, const physx::PxTransform& camera) {
    switch (key) {
    case('p'):
        if (active) {
            forceGens.push_back(new ForceExplosion(Vector3D(-90.0f, 10.0f, -90.0f), 500.0f, 10000.0f, 0.4f));
            m_ps->addForce(forceGens.back());
        }
        break;
    case('m'):
        m_ps->toogleForces();
        active = !active;
        break;
    case('+'):
        f1->increaseK(1.0f);
        f2->increaseK(1.0f);
        f3->increaseK(1.0f);
        f4->increaseK(1.0f);
        break;
    case('-'):
        f1->decreaseK(1.0f);
        f2->decreaseK(1.0f);
        f3->decreaseK(1.0f);
        f4->decreaseK(1.0f);
        break;
    }
}

void Scene6::cleanup() {
    delete m_ps;
    m_ps = nullptr;

    delete f1; f1 = nullptr;
    delete f2; f2 = nullptr;
    p1 = nullptr;
    p2 = nullptr;
    delete f3; f3 = nullptr;
    delete f4; f4 = nullptr;
    p3 = nullptr;
    p4 = nullptr;
    for (auto* fg : forceGens) {
        delete fg;
    }
    forceGens.clear();
}