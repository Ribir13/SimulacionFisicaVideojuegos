#include "ParticleGenerator.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include "ParticleSystem.h"

ParticleGenerator::ParticleGenerator(ParticleSystem* System, float SpawnTime, Vector3D Vel, Vector3D Pos, float LifeTime,
    TYPE type, float Spread, float Radius, float Mass) : 
    spawnTime(SpawnTime), vel(Vel), pos(Pos), lifeTime(LifeTime), mass(Mass),
     type(type), spread(Spread), radius(Radius), m_engine(std::random_device{}()), uniformDist(-1.0f, 1.0f), gaussDist(0.0f, 1.0f), system(System) {
    typedist = TYPEDIST::GAUSS;
    scaling = false;
    randColor = false;
}

ParticleGenerator::~ParticleGenerator() {
    for (auto* p : particles) {
        delete p;
    }
    particles.clear();
    for (auto* p : extraParticles) {
        delete p;
    }
    extraParticles.clear();
}

void ParticleGenerator::update(double dt) {
    timer += static_cast<float>(dt);

    if (timer >= spawnTime && (maxParticles < 0 || spawned < maxParticles)) {
        timer = 0.0f;
        newParticle();
        ++spawned;
    }

    for (auto it = particles.begin(); it != particles.end(); ) {
        Particle* p = *it;

        updateParticle(p, dt);

        Vector3D pPos = p->getPosition();

        if (p->isDead() || pPos.x < minLimits.x || pPos.x > maxLimits.x || pPos.y < minLimits.y || pPos.y > maxLimits.y ||
            pPos.z < minLimits.z || pPos.z > maxLimits.z) {
            delete p;
            it = particles.erase(it);
        }
        else {
            if (scaling) {
                p->updateScale();
            }
            ++it;
        }
    }
    for (auto* p : extraParticles) {
        updateParticle(p, dt);
    }
}

void ParticleGenerator::updateParticle(Particle* p, double dt) {
    p->update(dt);
    switch (integrator) {
    case EULER:
        p->integrateEuler(dt);
        break;
    case SEMI_EULER:
        p->integrateSemiEuler(dt);
        break;
    case VERLET:
        p->integrateVerlet(dt);
        break;
    }
}

Particle* ParticleGenerator::newParticle() {
    Vector3D pVel = vel;
    Vector3D pPos = pos;

    if (areaSpawn) {
        pPos.x += randVal(-areaWidth / 2.0f, areaWidth / 2.0f);
        pPos.z += randVal(-areaDepth / 2.0f, areaDepth / 2.0f);
    }

    float x = randVal(-1.0f, 1.0f);
    float y = randVal(-1.0f, 1.0f);
    float z = randVal(-1.0f, 1.0f);

    switch (type) {
    case POINT:
        pVel.x += x * spread;
        pVel.y += y * spread;
        pVel.z += z * spread;
        break;
    case CONE:
        break;
    }

    Vector4 theColor = color;
    if (randColor) {
        theColor.x = randVal(0.0f, 1.0f);
        theColor.y = randVal(0.0f, 1.0f);
        theColor.z = randVal(0.0f, 1.0f);
        theColor.w = 1.0f;
    }

    Particle* p = new Particle(mass, pPos, pVel, Vector3D(0.0f, 0.0f, 0.0f), 0.98f, lifeTime, shape, theColor, scale);

    for (auto* fg : system->getForces()) {
        p->addForceGenerator(fg);
    }
    particles.push_back(p);
    return p;
}

float ParticleGenerator::randVal(float min, float max) {
    switch (typedist) {
    case UNI:
        return std::uniform_real_distribution<float>(min, max)(m_engine);

    case GAUSS:
        float r = gaussDist(m_engine);
        if (r < min) {
            r = min;
        }
        else if (r > max) {
            r = max;
        }

        return r;
    }
}

void ParticleGenerator::custom(Particle::ParticleShape Shape, Vector4 Color, float Scale)
{
    shape = Shape;
    color = Color;
    scale = Scale;
}

void ParticleGenerator::addForceToParticles(Vector3D force) {
    for (auto* p : particles) {
        p->addForce(force);
    }
}
void ParticleGenerator::addForceGenerator(ForceGenerator* fg) {
    for (auto* p : particles) {
        p->addForceGenerator(fg);
    }
    for (auto* p : extraParticles) {
        p->addForceGenerator(fg);
    }
}

void ParticleGenerator::removeForceGenerator(ForceGenerator* fg) {
    for (auto* p : particles) {
        p->removeForceGenerator(fg);
    }
    for (auto* p : extraParticles) {
        p->removeForceGenerator(fg);
    }
}

Particle* ParticleGenerator::spawnParticle() {
    if (maxParticles >= 0 && spawned >= maxParticles) return nullptr;
    ++spawned;
    return newParticle();
}

void ParticleGenerator::addParticle(Particle* p) {
    for (auto* fg : system->getForces()) {
        p->addForceGenerator(fg);
    }
    extraParticles.push_back(p);
}

void ParticleGenerator::setSpawnArea(float width, float depth)
{
    areaWidth = width;
    areaDepth = depth;
    areaSpawn = true;
}

void ParticleGenerator::setLimits(Vector3D min, Vector3D max) {
    minLimits = min;
    maxLimits = max;
}