#pragma once
#include "BulletMotion.h"
#include "TimeStop.h"

class Texture;

using std::sin;
using std::cos;

class LaunchMotion : public BulletMotion
{
public:
	LaunchMotion(float delay, float speed) : m_delay(delay), m_speed(speed) {}
public:
	void Update() override
	{
		Bullet& bullet = Self();
		if (!m_ready)
		{
			m_dir = bullet.GetVelocity().Normalized();
			bullet.SetVelocity({});
			m_ready = true;
		}
		if (m_launched || TimeStop::IsStopped())
			return;
		m_timer += fDT;
		if (m_timer < m_delay)
			return;
		bullet.SetVelocity(m_dir * m_speed);
		m_launched = true;
	}
private:
	float m_delay;
	float m_speed;
	float m_timer = 0.f;
	Vec2 m_dir;
	bool m_ready = false;
	bool m_launched = false;
};

class FreezeMotion : public BulletMotion
{
public:
	void Update() override
	{
		Bullet& bullet = Self();
		bool stopped = TimeStop::IsStopped();
		if (stopped && !m_frozen)
		{
			m_saved = bullet.GetVelocity();
			bullet.SetVelocity({});
			m_frozen = true;
		}
		else if (!stopped && m_frozen)
		{
			bullet.SetVelocity(m_saved);
			m_frozen = false;
		}
	}
private:
	Vec2 m_saved;
	bool m_frozen = false;
};

class RewindMotion : public BulletMotion
{
public:
	RewindMotion(float delay, float brakeTime, Texture* returnTexture)
		: m_delay(delay), m_brakeTime(brakeTime), m_returnTexture(returnTexture) {}
public:
	void Update() override
	{
		if (m_done || TimeStop::IsStopped())
			return;
		Bullet& bullet = Self();
		m_timer += fDT;
		if (m_timer < m_delay)
			return;
		if (!m_braking)
		{
			m_origin = bullet.GetVelocity();
			m_braking = true;
		}
		float t = (m_timer - m_delay) / m_brakeTime;
		if (!m_returning && t >= 0.5f)
		{
			m_returning = true;
			if (m_returnTexture != nullptr)
				bullet.SetTexture(m_returnTexture);
		}
		if (t >= 1.f)
		{
			bullet.SetVelocity(-m_origin);
			m_done = true;
			return;
		}
		bullet.SetVelocity(m_origin * (1.f - 2.f * t));
	}
private:
	float m_delay;
	float m_brakeTime;
	float m_timer = 0.f;
	Texture* m_returnTexture;
	Vec2 m_origin;
	bool m_braking = false;
	bool m_returning = false;
	bool m_done = false;
};

class OrbitMotion : public BulletMotion
{
public:
	OrbitMotion(Vec2 pivot, float degPerSec) : m_pivot(pivot), m_degPerSec(degPerSec) {}
public:
	void Update() override
	{
		Bullet& bullet = Self();
		if (!m_ready)
		{
			Vec2 offset = bullet.GetPos() - m_pivot;
			m_radius = offset.Length();
			m_angle = offset.Angle();
			m_ready = true;
		}
		if (!TimeStop::IsStopped())
			m_angle += DegToRad(m_degPerSec) * fDT;
		bullet.SetPos(m_pivot + Vec2::FromAngle(m_angle) * m_radius);
	}
private:
	Vec2 m_pivot;
	float m_degPerSec;
	float m_radius = 0.f;
	float m_angle = 0.f;
	bool m_ready = false;
};

class MirrorMotion : public BulletMotion
{
public:
	MirrorMotion(Vec2 center, bool flipX, bool flipY) : m_center(center), m_flipX(flipX), m_flipY(flipY) {}
public:
	static Vec2 Reflect(Vec2 pos, Vec2 center, bool flipX, bool flipY)
	{
		return { flipX ? center.x * 2.f - pos.x : pos.x, flipY ? center.y * 2.f - pos.y : pos.y };
	}
	void Update() override
	{
		Bullet& bullet = Self();
		Object* target = bullet.GetTarget();
		if (target == nullptr)
			return;
		bullet.SetPos(Reflect(target->GetPos(), m_center, m_flipX, m_flipY));
	}
private:
	Vec2 m_center;
	bool m_flipX;
	bool m_flipY;
};

class PendulumMotion : public BulletMotion
{
public:
	PendulumMotion(Vec2 pivot, float length, float amplitudeDeg, float period)
		: m_pivot(pivot), m_length(length), m_amplitudeDeg(amplitudeDeg), m_period(period) {}
public:
	static Vec2 Evaluate(Vec2 pivot, float length, float amplitudeDeg, float period, float time)
	{
		float angle = DegToRad(amplitudeDeg) * sin(2.f * PI * time / period);
		return pivot + Vec2{ sin(angle), cos(angle) } * length;
	}
	void Update() override
	{
		if (!TimeStop::IsStopped())
			m_time += fDT;
		Self().SetPos(Evaluate(m_pivot, m_length, m_amplitudeDeg, m_period, m_time));
	}
private:
	Vec2 m_pivot;
	float m_length;
	float m_amplitudeDeg;
	float m_period;
	float m_time = 0.f;
};
