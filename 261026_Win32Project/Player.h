#pragma once
#include "Character.h"

class MainBoxUI;

class Player : public Character
{
public:
	Player();
	void Update() override;
	void Render(HDC hdc) override;
	void OnCollisionEnter(Collider* other) override;
public:
	void SetBox(MainBoxUI* box) { m_mainBox = box; }
	bool IsMoving() const { return m_isMoving; }
	bool IsInvincible() const { return m_invincibleTime > 0.f; }
public:
	void Move();
	void KeepInMainBox();
private:
	static constexpr float MAX_HP = 20.f;
	static constexpr float DEFAULT_SPEED = 100.f;
	static constexpr int DEFAULT_ATTACKPOWER = 5;
	static constexpr float BLINK_INTERVAL = 0.08f;
	static constexpr float RADIUS = 5.f;
private:
	MainBoxUI* m_mainBox = nullptr;
	bool m_isMoving = false;
	float m_invincibleTime = 0.f;
};