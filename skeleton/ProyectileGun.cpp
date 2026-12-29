#include "ProyectileGun.h"
#include "RenderUtils.hpp"
#include <GL/glut.h>
#include <cmath>

ProyectileGun::ProyectileGun(PxPhysics* physics, PxScene* scene, SistemaSolidoRigido* system): _physics(physics), _scene(scene), _system(system) {}

void ProyectileGun::setVar(float realMass, float realSpeed, float simSpeed, float radius, float lifeTime) {
	_realMass = realMass;
	_realSpeed = realSpeed;
	_simSpeed = simSpeed;
	_radius = radius;
	_lifeTime = lifeTime;
}

void ProyectileGun::shoot(int mouseX, int mouseY, const physx::PxTransform& camera)
{
	float width = glutGet(GLUT_WINDOW_WIDTH);
	float height = glutGet(GLUT_WINDOW_HEIGHT);

	//Ejes camara y otros datos
	PxVec3 pos = camera.p;
	PxVec3 forward = camera.q.rotate(PxVec3(0.0f, 0.0f, -1.0f));
	PxVec3 right = forward.cross(PxVec3(0.0f, 1.0f, 0.0f)).getNormalized();
	PxVec3 up = right.cross(forward);

	float fov = PxPi / 3.0f;
	float aspect = width / height;
	float t = tanf(fov / 2.0f);

	//Coord de raton
	float x = (2.0f * mouseX / width) - 1.0f;
	float y = 1.0f - (2.0f * mouseY / height);

	//Calculos finales
	PxVec3 localDir = PxVec3(x * aspect * t, y * t, -1.0f).getNormalized();
	PxVec3 dir = right * localDir.x + up * localDir.y + forward * (-localDir.z);
	dir.normalize();

	//Masa y cositas del proyectil
	float mass = _realMass * pow(_realSpeed, 2) / pow(_simSpeed, 2);
	SolidoRigido* projectile = SistemaSolidoRigido::crearEsferaDinamica(_physics, _scene, PxTransform(pos + dir * 2.0f), 
		_radius, mass / ((4.0f / 3.0f) * PxPi * pow(_radius, 3)), Vector4(0.2f, 0.2f, 0.2f, 1.0f), _lifeTime);

	projectile->comprobarDinamico()->setLinearVelocity(dir * _simSpeed);
	_system->agregar(projectile);
}