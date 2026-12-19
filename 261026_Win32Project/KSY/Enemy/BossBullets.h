#pragma once
#include "BulletSpec.h"

using std::shared_ptr;
using std::wstring;

namespace BossBullets
{
	shared_ptr<const BulletSpec> Pellet();
	shared_ptr<const BulletSpec> Shard();
	shared_ptr<const BulletSpec> FallingShard(float delay, float speed);
	shared_ptr<const BulletSpec> Ghost(bool flipX, bool flipY);
	shared_ptr<const BulletSpec> Seed(float fuse);
	shared_ptr<const BulletSpec> HandPellet(float degPerSec);
	shared_ptr<const BulletSpec> Bob(Vec2 pivot, float length, float amplitudeDeg, float period);
	shared_ptr<const BulletSpec> DialSpear(float delay, float speed, const wstring& textureKey = L"Bullet_Spear");
	shared_ptr<const BulletSpec> FrozenPellet();
	shared_ptr<const BulletSpec> RewindStar(float delay, float brakeTime, const wstring& returnTextureKey);
}
