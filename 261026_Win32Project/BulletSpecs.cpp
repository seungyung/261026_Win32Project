#include "BulletSpecs.h"
#include "Bullet.h"
#include "AccelMotion.h"

using std::make_shared;
using std::shared_ptr;

namespace BulletSpecs
{
	shared_ptr<const BulletSpec> Spear()
	{
		static shared_ptr<const BulletSpec> spec = [] {
			auto s = make_shared<BulletSpec>(BulletDesc{
				.textureKey = L"Bullet_Spear",
				.size = { 32.f, 8.f },
				.shapes = { HitShape{ ColliderType::Box, { 28.f, 4.f } } },
				.rotation = BulletRotation::FaceVelocity });
			s->With<AccelMotion>(160.f, 220.f);
			return s;
		}();
		return spec;
	}
}
