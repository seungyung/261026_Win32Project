#pragma once
#include "Collider.h"

using std::wstring;
using std::vector;

enum class BulletClip
{
	Free,
	InsideBox,
};

enum class BulletRotation
{
	Fixed,
	FaceVelocity,
	Spin,
};

struct HitShape
{
	ColliderType type = ColliderType::Circle;
	Vec2 size = {};
	Vec2 offset = {};
};

struct BulletDesc
{
	wstring textureKey = L"Bullet_Pellet";
	Vec2 size = { 10.f, 10.f };
	vector<HitShape> shapes = { HitShape{} };
	int damage = 1;
	float lifeTime = 8.f;
	float cullMargin = 120.f;
	bool destroyOnHit = true;
	BulletRotation rotation = BulletRotation::Fixed;
	float spinSpeed = 0.f;
	BulletClip clip = BulletClip::Free;
};
