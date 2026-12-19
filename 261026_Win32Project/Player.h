#pragma once
#include "Character.h"

using std::wstring;
using std::wstring_view;

class MainBoxUI;

enum class HeartMode
{
	Normal,
	Charge,
};

class Player : public Character
{
public:
	Player();
	void Update() override;
	void Render(HDC hdc) override;
	void OnCollisionEnter(Collider* other) override;
	void OnCollisionStay(Collider* other) override;
public:
	void SetBox(MainBoxUI* box) { m_mainBox = box; }
	bool IsMoving() const { return m_isMoving; }
	bool IsInvincible() const { return m_invincibleTime > 0.f; }
	void SetHeartKey(wstring_view key) { m_heartKey = key; }
	void ResetHeartKey() { m_heartKey = DEFAULT_HEART_KEY; }
	void SetHeartMode(HeartMode mode);
	HeartMode GetHeartMode() const { return m_heartMode; }
public:
	void Move();
	void KeepInMainBox();
private:
	void MoveCharge();
private:
	static constexpr float MAX_HP = 20.f;
	static constexpr float DEFAULT_SPEED = 100.f;
	static constexpr int DEFAULT_ATTACKPOWER = 5;
	static constexpr float BLINK_INTERVAL = 0.08f;
	static constexpr float RADIUS = 5.f;
	static constexpr wstring_view DEFAULT_HEART_KEY = L"Heart";
	static constexpr wstring_view CHARGE_HEART_KEY = L"Heart_Orange";
	static constexpr float CHARGE_SPEED = 120.f;
private:
	MainBoxUI* m_mainBox = nullptr;
	bool m_isMoving = false;
	float m_invincibleTime = 0.f;
	wstring m_heartKey{ DEFAULT_HEART_KEY };
	HeartMode m_heartMode = HeartMode::Normal;
	Vec2 m_chargeDir;
};