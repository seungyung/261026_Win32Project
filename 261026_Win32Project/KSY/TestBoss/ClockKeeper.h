#pragma once
#include "Enemy.h"

using std::wstring_view;

class Texture;

class ClockKeeper : public Enemy
{
public:
	ClockKeeper();
	~ClockKeeper() override;
public:
	void Update() override;
	void Render(HDC hdc) override;
	wstring_view GetName() const override;
public:
	void ShowPendulum(Vec2 pivot, float length, float amplitudeDeg, float period);
	void HidePendulum() { m_pendulumOn = false; }
protected:
	void BuildPhaseTwo() override;
private:
	void BuildPhaseOne();
	Texture* CurrentTexture() const;
	void DrawPendulum(HDC hdc, Vec2 center) const;
private:
	static constexpr float MAX_HP = 80.f;
	static constexpr float PHASE_TWO_RATIO = 0.5f;
	static constexpr wstring_view NAME = L"시계지기";
	static constexpr wstring_view MAD_NAME = L"폭주한 시계지기";
	static constexpr wstring_view TEXTURE_KEY = L"Clock_Keeper";
	static constexpr wstring_view FROZEN_TEXTURE_KEY = L"Clock_Keeper_Frozen";
	static constexpr wstring_view MAD_TEXTURE_KEY = L"Clock_Keeper_Mad";
	static constexpr wstring_view MAD_FROZEN_TEXTURE_KEY = L"Clock_Keeper_Mad_Frozen";
	static constexpr wstring_view REWIND_TEXTURE_KEY = L"Bullet_Star_Yellow";
	static constexpr wstring_view SLOW_SPEAR_TEXTURE_KEY = L"Bullet_Spear_Yellow";
	static constexpr float ROPE_START = 26.f;
	static constexpr float DIAL_RADIUS = 120.f;
	static constexpr float HAND_SPACING = 11.f;
	static constexpr float HAND_LENGTH = 116.f;

	static constexpr float HANDS_SPEED = 40.f;
	static constexpr Vec2 HANDS_START = { -60.f, 0.f };
	static constexpr Vec2 HANDS_BOX = { 170.f, 140.f };
	static constexpr float HANDS_TIME = 9.f;

	static constexpr float DIAL_DELAY = 0.5f;
	static constexpr float DIAL_SPEED = 150.f;
	static constexpr float DIAL_INTERVAL = 0.3f;
	static constexpr Vec2 DIAL_BOX = { 150.f, 130.f };
	static constexpr float DIAL_TIME = 8.f;

	static constexpr float PENDULUM_LENGTH = 160.f;
	static constexpr float PENDULUM_AMPLITUDE = 32.f;
	static constexpr float PENDULUM_PERIOD = 2.6f;
	static constexpr float PENDULUM_DROP_INTERVAL = 0.32f;
	static constexpr float PENDULUM_PELLET_SPEED = 64.f;
	static constexpr int PENDULUM_SHOT_COUNT = 2;
	static constexpr float PENDULUM_SHOT_SPREAD = 38.f;
	static constexpr Vec2 PENDULUM_BOX = { 200.f, 140.f };
	static constexpr float PENDULUM_TIME = 8.f;

	static constexpr float STOP_DELAY = 0.45f;
	static constexpr float STOP_SPEED = 160.f;
	static constexpr float STOP_RUN = 1.5f;
	static constexpr float STOP_FREEZE = 1.f;
	static constexpr float STOP_VOLLEY = 0.35f;
	static constexpr int STOP_RING = 7;
	static constexpr float STOP_RING_RADIUS = 46.f;
	static constexpr float STOP_RING_SPEED = 96.f;
	static constexpr Vec2 STOP_BOX = { 170.f, 140.f };
	static constexpr float STOP_TIME = 10.f;

	static constexpr float REWIND_DELAY = 1.f;
	static constexpr float REWIND_BRAKE = 0.5f;
	static constexpr float REWIND_INTERVAL = 0.55f;
	static constexpr int REWIND_FAN = 2;
	static constexpr float REWIND_SPREAD = 24.f;
	static constexpr float REWIND_SPEED = 104.f;
	static constexpr Vec2 REWIND_BOX = { 160.f, 140.f };
	static constexpr float REWIND_TIME = 8.f;

	static constexpr float MIDNIGHT_HAND_SPEED = 50.f;
	static constexpr float MIDNIGHT_SPEAR_DELAY = 0.55f;
	static constexpr float MIDNIGHT_SPEAR_SPEED = 144.f;
	static constexpr float MIDNIGHT_SLOW_SPEAR_SPEED = 90.f;
	static constexpr float MIDNIGHT_SPEAR_INTERVAL = 1.1f;
	static constexpr int MIDNIGHT_SPEAR_COUNT = 2;
	static constexpr Vec2 MIDNIGHT_START = { -43.f, -25.f };
	static constexpr Vec2 MIDNIGHT_BOX = { 170.f, 140.f };
	static constexpr float MIDNIGHT_TIME = 10.f;
private:
	Texture* m_texture = nullptr;
	Texture* m_frozenTexture = nullptr;
	Texture* m_madTexture = nullptr;
	Texture* m_madFrozenTexture = nullptr;
	bool m_pendulumOn = false;
	Vec2 m_pendulumPivot;
	float m_pendulumLength = 0.f;
	float m_pendulumAmplitude = 0.f;
	float m_pendulumPeriod = 1.f;
	float m_pendulumTime = 0.f;
};
