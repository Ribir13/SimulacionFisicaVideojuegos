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
    void keyPress(unsigned char key, const physx::PxTransform& camera) override;
    virtual void handleMouseCallback(float x, float y, const physx::PxTransform& cameraTransform) override;
    
    void spawnTarget(bool fromLeft);

private:
    //PISTOLA
    SistemaSolidoRigido* system = nullptr;
    ProyectileGun* gun = nullptr;
    float shootCooldown = 0.4f; 
    float shootTimer = 0.4f;

    int score = 0;

    //OBSTACLES SPAWN INFO
    float spawnTimer = 0.0f;
    float spawnIntervalMin = 0.8f, spawnIntervalMax = 1.4f;
    float nextSpawn = 0.0f;
    std::mt19937 rand{ std::random_device{}() };
    float randomInterval(float min, float max);

    //OBSTACLE STATS 
    float obsDistance = 30.0f;
    PxVec3 obsFrisbeeSize = PxVec3(2.0f, 0.5f, 2.0f);
    float obsDensity = 0.2f, obsLifeTime = 15.0f;

    //QUATERNION
    float frisbeeSpinSpeed = 15.0f;
    void rotateFrisbees(float dt);

    //Particulas y borrado de balas
    ParticleSystem* sparks = nullptr;
    ParticleGenerator* sparkGen = nullptr;
    ForceGravity* gravity = nullptr;
    void checkHits();
    void explode(PxVec3 position);

    //AGUA
    PxTransform waterTr;
    RenderItem* water = nullptr;

    //LLUVIA
    ParticleSystem* rain = nullptr;
    ParticleGenerator* rainGen = nullptr;

    //VIENTO
    bool vientoActivo = false;
    ForceWind* wind = nullptr;

    //inicio del juego juas juas
    bool started = false;
};