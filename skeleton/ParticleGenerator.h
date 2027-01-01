#pragma once

#include "Particle.h"
#include <vector>
#include <random>
#include "ForceGravity.h"

class ParticleSystem;

class ParticleGenerator
{
public:
    enum TYPE {
        POINT,
        CONE
    };

    enum TYPEDIST {
        UNI,
        GAUSS
    };

    enum INTEGRATOR {
        EULER,
        SEMI_EULER,
        VERLET
    };

    ParticleGenerator(ParticleSystem* System, float SpawnTime, Vector3D Vel, Vector3D Pos, float LifeTime,
        TYPE type = POINT, float Spread = 5.3f, float Radius = 1.0f, float Mass = 1.0f); //variables opcionales .
    ~ParticleGenerator();

    void update(double dt);
    void updateParticle(Particle* p, double dt);
    void setDist(TYPEDIST t) { typedist = t; };

    Particle* newParticle();
    Particle* spawnParticle();
    void addForceGenerator(ForceGenerator* fg);
    void removeForceGenerator(ForceGenerator* fg);

    void integrateParticles(double dt);

    void custom(Particle::ParticleShape Shape, Vector4 Color, float Scale = 2.0f);

    void setScaling(bool s) { scaling = s; }
    void setRandColor(bool s) { randColor = s; }
    void setIntegrator(INTEGRATOR i) { integrator = i; }
    void setMaxParticles(int m) { maxParticles = m; }
    void setLimits(Vector3D min, Vector3D max);

    void addForceToParticles(Vector3D force);

    void addParticle(Particle* p);

    void setPosition(Vector3D p) {pos = p;}	

    void setSpawnArea(float width, float depth);


private:
    std::vector<Particle*> particles;

    float spawnTime;
    Vector3D vel;
    Vector3D pos;
    float lifeTime;
    float mass;

    TYPE type;
    TYPEDIST typedist;
    float spread;
    float radius;

    bool scaling;
    bool randColor;

    float timer = 0.0f;

    std::mt19937 m_engine;
    std::uniform_real_distribution<float> uniformDist;
    std::normal_distribution<float> gaussDist;

    float randVal(float min, float max);

    ParticleSystem* system;

    Particle::ParticleShape shape = Particle::ParticleShape::Sphere;
    Vector4 color = Vector4(1, 1, 1, 1);
    float scale = 2.0f;

    INTEGRATOR integrator = VERLET;
    int maxParticles = -1;
    int spawned = 0;

    float minHeight = -0.0f;

    std::vector<Particle*> extraParticles;

    bool areaSpawn = false;
    float areaWidth, areaDepth;

    Vector3D minLimits = Vector3D(-100000.0f, -100000.0f, -100000.0f);
    Vector3D maxLimits = Vector3D(100000.0f, 100000.0f, 100000.0f);
};