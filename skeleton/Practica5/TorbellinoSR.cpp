#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;
	Vector3 r = solido->getPosicion() - _centro;
	Vector3 v(-r.z, 50.0f - r.y, r.x);
	const float k1 = _intensidad * 0.1f;
	d->addForce((v - d->getLinearVelocity()) * k1);
}
