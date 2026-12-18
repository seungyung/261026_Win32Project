#pragma once
#include "Component.h"
#include "Bullet.h"

class BulletMotion : public Component
{
protected:
	Bullet& Self() const { return *static_cast<Bullet*>(GetOwner()); }
};
