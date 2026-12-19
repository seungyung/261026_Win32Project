#include "BossBullets.h"
#include "Bullet.h"
#include "BossMotions.h"
#include "BattleSettings.h"
#include "ResourceManager.h"

using std::make_shared;
using std::shared_ptr;
using std::wstring;

namespace
{
	BulletDesc PelletDesc()
	{
		return BulletDesc{
			.textureKey = L"Bullet_Pellet",
			.size = { 8.f, 8.f },
			.shapes = { HitShape{ ColliderType::Circle, { 6.f, 6.f } } } };
	}

	BulletDesc ShardDesc()
	{
		return BulletDesc{
			.textureKey = L"Bullet_Triangle",
			.size = { 12.f, 12.f },
			.shapes = { HitShape{ ColliderType::Circle, { 8.f, 8.f } } },
			.rotation = BulletRotation::Spin,
			.spinSpeed = 300.f };
	}
}

namespace BossBullets
{
	shared_ptr<const BulletSpec> Pellet()
	{
		static shared_ptr<const BulletSpec> spec = make_shared<BulletSpec>(PelletDesc());
		return spec;
	}

	shared_ptr<const BulletSpec> Shard()
	{
		static shared_ptr<const BulletSpec> spec = make_shared<BulletSpec>(ShardDesc());
		return spec;
	}

	shared_ptr<const BulletSpec> FallingShard(float delay, float speed)
	{
		auto spec = make_shared<BulletSpec>(ShardDesc());
		spec->With<LaunchMotion>(delay, speed);
		return spec;
	}

	shared_ptr<const BulletSpec> Ghost(bool flipX, bool flipY)
	{
		auto spec = make_shared<BulletSpec>(BulletDesc{
			.textureKey = L"Heart_Purple",
			.size = Layout::DEFAULT_PLAYER_SIZE,
			.shapes = { HitShape{ ColliderType::Circle, { 10.f, 10.f } } },
			.damage = 2,
			.lifeTime = 60.f,
			.destroyOnHit = false });
		spec->With<MirrorMotion>(Layout::DEFEND_BOX_POS, flipX, flipY);
		return spec;
	}

	shared_ptr<const BulletSpec> Seed(float fuse)
	{
		return make_shared<BulletSpec>(BulletDesc{
			.textureKey = L"Bullet_Star",
			.size = { 16.f, 16.f },
			.shapes = { HitShape{ ColliderType::Circle, { 10.f, 10.f } } },
			.lifeTime = fuse,
			.destroyOnHit = false,
			.rotation = BulletRotation::Spin,
			.spinSpeed = 240.f });
	}

	shared_ptr<const BulletSpec> HandPellet(float degPerSec)
	{
		BulletDesc desc = PelletDesc();
		desc.lifeTime = 60.f;
		desc.destroyOnHit = false;
		auto spec = make_shared<BulletSpec>(desc);
		spec->With<OrbitMotion>(Layout::DEFEND_BOX_POS, degPerSec);
		return spec;
	}

	shared_ptr<const BulletSpec> Bob(Vec2 pivot, float length, float amplitudeDeg, float period)
	{
		auto spec = make_shared<BulletSpec>(BulletDesc{
			.textureKey = L"Bullet_Ring",
			.size = { 20.f, 20.f },
			.shapes = { HitShape{ ColliderType::Circle, { 14.f, 14.f } } },
			.damage = 2,
			.lifeTime = 60.f,
			.destroyOnHit = false });
		spec->With<PendulumMotion>(pivot, length, amplitudeDeg, period);
		return spec;
	}

	shared_ptr<const BulletSpec> DialSpear(float delay, float speed, const wstring& textureKey)
	{
		auto spec = make_shared<BulletSpec>(BulletDesc{
			.textureKey = textureKey,
			.size = { 32.f, 8.f },
			.shapes = { HitShape{ ColliderType::Box, { 28.f, 4.f } } },
			.damage = 2,
			.rotation = BulletRotation::FaceVelocity });
		spec->With<LaunchMotion>(delay, speed);
		spec->With<FreezeMotion>();
		return spec;
	}

	shared_ptr<const BulletSpec> FrozenPellet()
	{
		static shared_ptr<const BulletSpec> spec = [] {
			auto s = make_shared<BulletSpec>(PelletDesc());
			s->With<FreezeMotion>();
			return s;
		}();
		return spec;
	}

	shared_ptr<const BulletSpec> RewindStar(float delay, float brakeTime, const wstring& returnTextureKey)
	{
		auto spec = make_shared<BulletSpec>(BulletDesc{
			.textureKey = L"Bullet_Star",
			.size = { 14.f, 14.f },
			.shapes = { HitShape{ ColliderType::Circle, { 8.f, 8.f } } },
			.rotation = BulletRotation::Spin,
			.spinSpeed = -360.f });
		spec->With<RewindMotion>(delay, brakeTime, GET_SINGLE(ResourceManager)->GetTexture(returnTextureKey));
		spec->With<FreezeMotion>();
		return spec;
	}
}
