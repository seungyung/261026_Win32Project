#include "BulletPattern.h"
#include "MainBoxUI.h"
#include "Player.h"
#include "Enemy.h"

using std::clamp;

void BulletPattern::Start(const PatternContext& ctx, const vector<shared_ptr<const BulletSpec>>& bullets, optional<BulletClip> clip)
{
	m_ctx = ctx;
	m_bullets = &bullets;
	m_clip = clip;
	m_time = 0.f;
	OnStart();
}

void BulletPattern::Update()
{
	m_time += fDT;
	OnUpdate();
}

Bullet* BulletPattern::Fire(Vec2 pos, Vec2 velocity, int slot)
{
	if (SlotCount() == 0)
		return nullptr;
	const BulletSpec& spec = *(*m_bullets)[clamp(slot, 0, SlotCount() - 1)];
	SpawnInfo info{ m_ctx.scene, m_ctx.box, m_ctx.player, pos, velocity, m_clip.value_or(spec.GetDesc().clip) };
	return spec.Spawn(info);
}

void BulletPattern::FireRing(Vec2 center, int count, float speed, float startDeg, int slot)
{
	if (count <= 0)
		return;
	float step = 360.f / count;
	for (int i = 0; i < count; ++i)
		Fire(center, Vec2::FromAngle(DegToRad(startDeg + step * i)) * speed, slot);
}

void BulletPattern::FireFan(Vec2 from, Vec2 dir, int count, float spreadDeg, float speed, int slot)
{
	float base = RadToDeg(dir.Angle()) - spreadDeg / 2.f;
	float step = count > 1 ? spreadDeg / (count - 1) : 0.f;
	if (count == 1)
		base = RadToDeg(dir.Angle());
	for (int i = 0; i < count; ++i)
		Fire(from, Vec2::FromAngle(DegToRad(base + step * i)) * speed, slot);
}

Bullet* BulletPattern::FireAimed(Vec2 from, float speed, int slot)
{
	return Fire(from, (PlayerPos() - from).Normalized() * speed, slot);
}

bool BulletPattern::Every(float interval, float& timer)
{
	timer += fDT;
	if (timer < interval)
		return false;
	timer -= interval;
	return true;
}

int BulletPattern::SlotCount() const
{
	return m_bullets ? static_cast<int>(m_bullets->size()) : 0;
}

RECT BulletPattern::BoxRect() const
{
	return m_ctx.box->GetInnerRect();
}

Vec2 BulletPattern::BoxCenter() const
{
	return m_ctx.box->GetPos();
}

Vec2 BulletPattern::PlayerPos() const
{
	return m_ctx.player->GetPos();
}

Vec2 BulletPattern::EnemyPos() const
{
	return m_ctx.enemy->GetPos();
}
