#include "LanceEnemy.h"
#include "AimedFanPattern.h"
#include "BulletSpecs.h"
#include "ResourceManager.h"
#include "KSY/Enemy/Lancer/LancerPatterns.h"
#include "KSY/Enemy/BossBullets.h"

using std::wstring;

LanceEnemy::LanceEnemy() : Enemy(MAX_HP)
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(wstring(TEXTURE_KEY));
	m_enragedTexture = GET_SINGLE(ResourceManager)->GetTexture(wstring(ENRAGED_TEXTURE_KEY));
	BuildPhaseOne();
	SetPhaseTwo(PHASE_TWO_RATIO);
}

void LanceEnemy::BuildPhaseOne()
{
	AddAttack<AimedFanPattern>({ BulletSpecs::Spear() }, FAN_COUNT, FAN_SPREAD, FAN_SPEED, FAN_INTERVAL)
		.Duration(FAN_TIME);
	AddAttack<SpearWallPattern>({ BossBullets::DialSpear(WALL_DELAY, WALL_SPEED) }, HeartMode::Normal, WALL_INTERVAL, WALL_COUNT, WALL_GAP, false)
		.BoxSize(WALL_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(WALL_TIME);
	AddAttack<LanceThrustPattern>({ BossBullets::DialSpear(THRUST_DELAY, THRUST_SPEED) }, HeartMode::Normal, THRUST_INTERVAL, THRUST_COUNT, THRUST_OUTSET)
		.BoxSize(THRUST_BOX)
		.Duration(THRUST_TIME);
}

void LanceEnemy::BuildPhaseTwo()
{
	AddAttack<SpearWallPattern>({ BossBullets::DialSpear(CHARGE_WALL_DELAY, CHARGE_WALL_SPEED) }, HeartMode::Charge, CHARGE_WALL_INTERVAL, CHARGE_WALL_COUNT, CHARGE_WALL_GAP, true)
		.BoxSize(CHARGE_WALL_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(CHARGE_WALL_TIME);
	AddAttack<LanceThrustPattern>({ BossBullets::DialSpear(DOUBLE_THRUST_DELAY, DOUBLE_THRUST_SPEED) }, HeartMode::Normal, DOUBLE_THRUST_INTERVAL, DOUBLE_THRUST_COUNT, THRUST_OUTSET)
		.BoxSize(DOUBLE_THRUST_BOX)
		.Duration(DOUBLE_THRUST_TIME);
	AddAttack<LanceThrustPattern>({ BossBullets::DialSpear(CHARGE_THRUST_DELAY, CHARGE_THRUST_SPEED) }, HeartMode::Charge, CHARGE_THRUST_INTERVAL, CHARGE_THRUST_COUNT, THRUST_OUTSET)
		.BoxSize(CHARGE_THRUST_BOX)
		.Duration(CHARGE_THRUST_TIME);
}

wstring_view LanceEnemy::GetName() const
{
	return GetPhase() == EnemyPhase::One ? NAME : ENRAGED_NAME;
}

void LanceEnemy::Render(HDC hdc)
{
	if (IsHiddenByDeath())
		return;
	Vec2 center = GetPos() + GetShakeOffset();
	Texture* texture = GetPhase() == EnemyPhase::Two ? m_enragedTexture : m_texture;
	Utils::DrawTexture(hdc, texture, center, GetSize());
	DrawPhaseFlash(hdc, center);
}
