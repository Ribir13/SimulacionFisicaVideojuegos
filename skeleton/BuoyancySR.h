#pragma once

#include "Practica5/GeneradorFuerzaSR.h"

class BuoyancySR : public GeneradorFuerzaSR {
public:
    BuoyancySR(float h, float V, float d);
    void updateForce(SolidoRigido* solido) override;

    void setVolume(float v) { _volume = v; }
    float getVolume() const { return _volume; }

protected:
    float _height;
    float _volume;
    float _liquid_density;
    float _gravity = 9.8f;
};