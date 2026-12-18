#pragma once
#include "BulletMotion.h"

using std::clamp;

class AccelMotion : public BulletMotion
{
public:
	AccelMotion(float accel, float maxSpeed) : m_accel(accel), m_maxSpeed(maxSpeed) {}
public:
	void Update() override
	{
		Bullet& bullet = Self();
		Vec2 velocity = bullet.GetVelocity();
		float speed = clamp(velocity.Length() + m_accel * fDT, 0.f, m_maxSpeed);
		bullet.SetVelocity(velocity.Normalized() * speed);
	}
private:
	float m_accel;
	float m_maxSpeed;
};
