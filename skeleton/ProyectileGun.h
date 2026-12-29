#pragma once
#include "Practica5/SistemaSolidoRigido.h"

class ProyectileGun {
public:
	ProyectileGun(PxPhysics* physics, PxScene* scene, SistemaSolidoRigido* system);

	void setVar(float realMass, float realSpeed, float simSpeed, float radius, float lifeTime);
	void shoot(int mouseX, int mouseY, const physx::PxTransform& camera);

private:
	PxPhysics* _physics;
	PxScene* _scene;
	SistemaSolidoRigido* _system;

	float _realMass, _realSpeed, _simSpeed, _radius, _lifeTime;
};