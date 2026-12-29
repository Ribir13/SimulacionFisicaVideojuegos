#include "SceneFinal.h"
#include "Practica5/EscenaSolidosRigidos.h"

extern EscenaSolidosRigidos gEscenaP5;

void SceneFinal::init() {
    system = gEscenaP5.getSystem();
    system->activarGravedad(true);
    gun = new ProyectileGun(gEscenaP5.getPhysics(), gEscenaP5.getScene(), system);
    gun->setVar(0.15f, 300.0f, 60.0f, 0.25f, 2.5f);
}

void SceneFinal::update(double dt) {
}

void SceneFinal::cleanup() {
    delete gun;
    gun = nullptr;
    if (gEscenaP5.getSystem()) {
        gEscenaP5.getSystem()->clear();
    }
    system = nullptr;
}

void SceneFinal::handleMouseCallback(float x, float y, const physx::PxTransform& cameraTransform) {
    gun->shoot(static_cast<int>(x), static_cast<int>(y), cameraTransform);
}