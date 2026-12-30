#pragma once
#include "Scene.h"
#include "ProyectileGun.h"

class SceneFinal :
    public Scene
{
public:
    explicit SceneFinal(std::string name) : Scene(std::move(name)) {}

    void init() override;
    void update(double dt) override;
    void cleanup() override;
    virtual void handleMouseCallback(float x, float y, const physx::PxTransform& cameraTransform) override;
    
    void spawnTarget(bool fromLeft);
private:
    SistemaSolidoRigido* system = nullptr;
    ProyectileGun* gun = nullptr;

    //OBSTACLES SPAWN INFO
    float spawnTimer = 0.0f;
    float spawnIntervalMin = 1.25f, spawnIntervalMax = 2.0f;
    float nextSpawn = 0.0f;
    std::mt19937 rand{ std::random_device{}() };
    float randomInterval(float min, float max);

    //OBSTACLE STATS 
    float obsDistance = 30.0f;
    PxVec3 obsFrisbeeSize = PxVec3(2.0f, 0.5f, 2.0f);
    float obsDensity = 0.1f, obsLifeTime = 8.0f;
};