#include "BuoyancySR.h"

BuoyancySR::BuoyancySR(float h, float V, float d)
{
    _height = h;
    _volume = V;
    _liquid_density = d;
}

void BuoyancySR::updateForce(SolidoRigido* solido)
{
    PxRigidDynamic* d = solido->comprobarDinamico();
    if (!d) return;
    float h = solido->getPosicion().y;
    float h0 = 10.0f;
    float immersed = 0.0f;
    Vector3 f(0.0f, 0.0f, 0.0f);

    if (h - h0 > _height * 0.5f) {
        immersed = 0.0f;
    }
    else if (h0 - h > _height * 0.5f) {
        // Totally immersed
        immersed = 1.0f;
    }
    else {
        immersed = (h0 - h) / _height + 0.5f;
    }

    f.y = _liquid_density * _volume * immersed * _gravity;
    d->addForce(f);
}