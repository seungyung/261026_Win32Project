#pragma once
#include "Character.h"

class MainBoxUI;

class Player : public Character
{
public:
	Player();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetBox(MainBoxUI* box) { m_mainBox = box; }
	bool IsMoving() const { return m_isMoving; }
public:
	void Move();
	void KeepInMainBox();
private:
	static constexpr float MAX_HP = 20.f;
	static constexpr float DEFAULT_SPEED = 120.f;
	static constexpr int DEFAULT_ATTACKPOWER = 5;
private:
	MainBoxUI* m_mainBox = nullptr;
	bool m_isMoving = false;
	//Drawing¿ë »ó¼ö
private:
	static constexpr float RADIUS = 5.f;
};