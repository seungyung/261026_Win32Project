#include "BulletAttack.h"
#include "Bullet.h"

void BulletAttack::End()
{
	m_pattern->End();
	Bullet::DestroyAll();
}
