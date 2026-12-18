#include "pch.h"
#include "Attack.h"
#include "Bullet.h"
#include "Player.h"

using std::clamp;

Bullet* Attack::SpawnBullet(const PatternContext& ctx, int slot, Vec2 pos, Vec2 velocity) const
{
	if (m_bullets.empty())
		return nullptr;
	const BulletSpec& spec = *m_bullets[clamp(slot, 0, GetSlotCount() - 1)];
	SpawnInfo info{ ctx.scene, ctx.box, ctx.player, pos, velocity, m_clip.value_or(spec.GetDesc().clip) };
	return spec.Spawn(info);
}

void Attack::End()
{
	Bullet::DestroyAll();
}
