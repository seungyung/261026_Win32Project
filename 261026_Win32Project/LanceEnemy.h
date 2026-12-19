#pragma once
#include "Enemy.h"

using std::wstring_view;

class Texture;

class LanceEnemy : public Enemy
{
public:
	LanceEnemy();
public:
	void Render(HDC hdc) override;
	wstring_view GetName() const override;
protected:
	void BuildPhaseTwo() override;
private:
	void BuildPhaseOne();
private:
	static constexpr float MAX_HP = 80.f;
	static constexpr float PHASE_TWO_RATIO = 0.5f;
	static constexpr wstring_view NAME = L"창지기";
	static constexpr wstring_view ENRAGED_NAME = L"성난 창지기";
	static constexpr wstring_view TEXTURE_KEY = L"Lancer";
	static constexpr wstring_view ENRAGED_TEXTURE_KEY = L"Lancer_Enraged";

	static constexpr int FAN_COUNT = 3;
	static constexpr float FAN_SPREAD = 40.f;
	static constexpr float FAN_SPEED = 100.f;
	static constexpr float FAN_INTERVAL = 1.f;
	static constexpr float FAN_TIME = 7.f;

	static constexpr float WALL_DELAY = 0.5f;
	static constexpr float WALL_SPEED = 120.f;
	static constexpr float WALL_INTERVAL = 1.3f;
	static constexpr int WALL_COUNT = 9;
	static constexpr int WALL_GAP = 1;
	static constexpr Vec2 WALL_BOX = { 170.f, 130.f };
	static constexpr float WALL_TIME = 8.f;

	static constexpr float THRUST_DELAY = 0.5f;
	static constexpr float THRUST_SPEED = 150.f;
	static constexpr float THRUST_INTERVAL = 0.6f;
	static constexpr int THRUST_COUNT = 1;
	static constexpr float THRUST_OUTSET = 24.f;
	static constexpr Vec2 THRUST_BOX = { 150.f, 130.f };
	static constexpr float THRUST_TIME = 8.f;

	static constexpr float CHARGE_WALL_DELAY = 0.6f;
	static constexpr float CHARGE_WALL_SPEED = 100.f;
	static constexpr float CHARGE_WALL_INTERVAL = 1.6f;
	static constexpr int CHARGE_WALL_COUNT = 9;
	static constexpr int CHARGE_WALL_GAP = 2;
	static constexpr Vec2 CHARGE_WALL_BOX = { 170.f, 140.f };
	static constexpr float CHARGE_WALL_TIME = 9.f;

	static constexpr float DOUBLE_THRUST_DELAY = 0.5f;
	static constexpr float DOUBLE_THRUST_SPEED = 150.f;
	static constexpr float DOUBLE_THRUST_INTERVAL = 0.8f;
	static constexpr int DOUBLE_THRUST_COUNT = 2;
	static constexpr Vec2 DOUBLE_THRUST_BOX = { 160.f, 130.f };
	static constexpr float DOUBLE_THRUST_TIME = 8.f;

	static constexpr float CHARGE_THRUST_DELAY = 0.6f;
	static constexpr float CHARGE_THRUST_SPEED = 120.f;
	static constexpr float CHARGE_THRUST_INTERVAL = 0.9f;
	static constexpr int CHARGE_THRUST_COUNT = 1;
	static constexpr Vec2 CHARGE_THRUST_BOX = { 170.f, 140.f };
	static constexpr float CHARGE_THRUST_TIME = 9.f;
private:
	Texture* m_texture = nullptr;
	Texture* m_enragedTexture = nullptr;
};
