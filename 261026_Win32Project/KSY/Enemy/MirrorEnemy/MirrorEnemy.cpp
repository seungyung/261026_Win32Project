#include "MirrorEnemy.h"
#include "KSY/Enemy/BossBullets.h"
#include "ResourceManager.h"

using std::move;
using std::sin;
using std::wstring;
using std::shared_ptr;

MirrorEnemy::MirrorEnemy() : Enemy(MAX_HP)
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(wstring(TEXTURE_KEY));
	m_brokenTexture = GET_SINGLE(ResourceManager)->GetTexture(wstring(BROKEN_TEXTURE_KEY));
	BuildPhaseOne();
	SetPhaseTwo(PHASE_TWO_RATIO);
}

void MirrorEnemy::BuildPhaseOne()
{
	AddAttack<MirrorRainPattern>({ BossBullets::FallingShard(RAIN_DELAY, RAIN_SPEED) }, RAIN_INTERVAL, false)
		.BoxSize(RAIN_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(RAIN_TIME);
	AddReflection({ { true, false } }, REFLECTION_INTERVAL, REFLECTION_SPEED, REFLECTION_FAN)
		.BoxSize(REFLECTION_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(REFLECTION_TIME);
	AddAttack<KaleidoFanPattern>({ BossBullets::Shard() }, KALEIDO_COUNT, KALEIDO_SPREAD, KALEIDO_SPEED, KALEIDO_INTERVAL)
		.BoxSize(KALEIDO_BOX)
		.Duration(KALEIDO_TIME);
}

void MirrorEnemy::BuildPhaseTwo()
{
	AddAttack<MirrorRainPattern>({ BossBullets::FallingShard(STORM_DELAY, STORM_SPEED) }, STORM_INTERVAL, true)
		.BoxSize(STORM_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(STORM_TIME);
	AddReflection({ { true, false }, { false, true }, { true, true } }, PRISON_INTERVAL, PRISON_SPEED, PRISON_FAN)
		.BoxSize(PRISON_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(PRISON_TIME);
	AddAttack<ShatterPattern>({ BossBullets::Seed(SEED_FUSE), BossBullets::Shard() }, SEED_INTERVAL, SEED_FUSE, SHATTER_COUNT, SHATTER_SPEED)
		.BoxSize(SHATTER_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(SHATTER_TIME);
}

BulletAttack& MirrorEnemy::AddReflection(vector<MirrorAxis> axes, float fireInterval, float pelletSpeed, int fanCount)
{
	vector<shared_ptr<const BulletSpec>> bullets{ BossBullets::Pellet() };
	for (const MirrorAxis& axis : axes)
		bullets.push_back(BossBullets::Ghost(axis.x, axis.y));
	return AddAttack<ReflectionPattern>(move(bullets), move(axes), fireInterval, pelletSpeed, fanCount);
}

wstring_view MirrorEnemy::GetName() const
{
	return GetPhase() == EnemyPhase::One ? NAME : BROKEN_NAME;
}

void MirrorEnemy::Render(HDC hdc)
{
	if (IsHiddenByDeath())
		return;
	Vec2 center = GetPos() + GetShakeOffset();
	Vec2 body = center + Vec2{ 0.f, sin(GetTime() * BOB_SPEED) * BOB_HEIGHT };
	Texture* texture = GetPhase() == EnemyPhase::Two ? m_brokenTexture : m_texture;
	Utils::DrawTexture(hdc, texture, body, GetSize());
	DrawPhaseFlash(hdc, center);
}
