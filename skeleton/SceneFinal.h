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

private:
    SistemaSolidoRigido* system = nullptr;
    ProyectileGun* gun = nullptr;
};