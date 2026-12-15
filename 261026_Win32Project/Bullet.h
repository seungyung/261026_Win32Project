#pragma once
#include "Object.h"
#include "CircleCollider.h"

class Bullet : public Object
{
public:
	Bullet(float speed)
	{
		m_collider = AddComponent<CircleCollider>(RADIUS);
		m_collider->SetTrigger(true);

		m_speed = speed;
	}
public:
	void SetDir(Vec2 dir) { m_dir = dir; }
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Stop();
	void Move();
private:
	static constexpr float RADIUS = 5.f;
	bool m_isMoving;
	float m_speed;
	Vec2 m_dir;
	CircleCollider* m_collider;
};
