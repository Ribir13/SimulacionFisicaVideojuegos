#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;
	// F = k1 * (v_viento - v)
	const float k1 = 1.0f;
	d->addForce((_vel - d->getLinearVelocity()) * k1);
}
