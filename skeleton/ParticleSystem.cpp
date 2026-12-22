#include "ParticleSystem.h"


ParticleSystem::ParticleSystem() {

}

ParticleSystem::~ParticleSystem() {
    for (auto* p : partGens) {
        delete p;
    }
    partGens.clear();
}

void ParticleSystem::update(double dt) {
    for (auto it = partGens.begin(); it != partGens.end(); ++it) {
        ParticleGenerator* p = *it;
        p->update(dt);
    }
}

ParticleGenerator* ParticleSystem::addGen(float SpawnTime, Vector3D Vel, Vector3D Pos, float LifeTime,
    ParticleGenerator::TYPE type, float Spread, float Radius, float Mass) {
    ParticleGenerator* pg = new ParticleGenerator(this, SpawnTime, Vel, Pos, LifeTime, type, Spread, Radius, Mass);

    partGens.push_back(pg);
    return pg;
}

void ParticleSystem::addForce(ForceGenerator* fg) {
    forceGens.push_back(fg);
    for (auto* pg : partGens) {
        pg->addForceGenerator(fg);
    }
}

void ParticleSystem::removeForce(ForceGenerator* fg) {
    auto it = std::find(forceGens.begin(), forceGens.end(), fg);
    if (it != forceGens.end()) forceGens.erase(it);
    for (auto* pg : partGens) {
        pg->removeForceGenerator(fg);
    }
}

void ParticleSystem::toogleForces() {
    for (ForceGenerator* fg : forceGens) {
        fg->setActive(!fg->getActive());
    }
}
