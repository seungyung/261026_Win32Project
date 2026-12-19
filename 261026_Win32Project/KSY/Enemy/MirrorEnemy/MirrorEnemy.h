#pragma once
#include "Enemy.h"
#include "MirrorPatterns.h"

using std::wstring_view;
using std::vector;

class Texture;

class MirrorEnemy : public Enemy
{
public:
	MirrorEnemy();
public:
	void Render(HDC hdc) override;
	wstring_view GetName() const override;
protected:
	void BuildPhaseTwo() override;
private:
	void BuildPhaseOne();
	BulletAttack& AddReflection(vector<MirrorAxis> axes, float fireInterval, float pelletSpeed, int fanCount);
private:
	static constexpr float MAX_HP = 120.f;
	static constexpr float PHASE_TWO_RATIO = 0.5f;
	static constexpr wstring_view NAME = L"거울 괴물";
	static constexpr wstring_view BROKEN_NAME = L"깨진 거울 괴물";
	static constexpr wstring_view TEXTURE_KEY = L"Mirror_Enemy";
	static constexpr wstring_view BROKEN_TEXTURE_KEY = L"Mirror_Enemy_Broken";
	static constexpr float BOB_SPEED = 2.f;
	static constexpr float BOB_HEIGHT = 3.f;

	static constexpr float RAIN_DELAY = 0.45f;
	static constexpr float RAIN_SPEED = 150.f;
	static constexpr float RAIN_INTERVAL = 0.32f;
	static constexpr Vec2 RAIN_BOX = { 170.f, 130.f };
	static constexpr float RAIN_TIME = 7.f;

	static constexpr float REFLECTION_INTERVAL = 1.1f;
	static constexpr float REFLECTION_SPEED = 95.f;
	static constexpr int REFLECTION_FAN = 1;
	static constexpr Vec2 REFLECTION_BOX = { 200.f, 120.f };
	static constexpr float REFLECTION_TIME = 7.f;

	static constexpr int KALEIDO_COUNT = 3;
	static constexpr float KALEIDO_SPREAD = 36.f;
	static constexpr float KALEIDO_SPEED = 115.f;
	static constexpr float KALEIDO_INTERVAL = 0.9f;
	static constexpr Vec2 KALEIDO_BOX = { 160.f, 130.f };
	static constexpr float KALEIDO_TIME = 7.f;

	static constexpr float STORM_DELAY = 0.4f;
	static constexpr float STORM_SPEED = 170.f;
	static constexpr float STORM_INTERVAL = 0.24f;
	static constexpr Vec2 STORM_BOX = { 160.f, 130.f };
	static constexpr float STORM_TIME = 8.f;

	static constexpr float PRISON_INTERVAL = 0.75f;
	static constexpr float PRISON_SPEED = 105.f;
	static constexpr int PRISON_FAN = 3;
	static constexpr Vec2 PRISON_BOX = { 190.f, 130.f };
	static constexpr float PRISON_TIME = 8.f;

	static constexpr float SEED_FUSE = 0.9f;
	static constexpr float SEED_INTERVAL = 0.5f;
	static constexpr int SHATTER_COUNT = 4;
	static constexpr float SHATTER_SPEED = 95.f;
	static constexpr Vec2 SHATTER_BOX = { 180.f, 130.f };
	static constexpr float SHATTER_TIME = 8.f;
private:
	Texture* m_texture = nullptr;
	Texture* m_brokenTexture = nullptr;
};
