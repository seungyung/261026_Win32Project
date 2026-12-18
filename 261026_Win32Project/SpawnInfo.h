#pragma once
#include "BulletDesc.h"

class Scene;
class MainBoxUI;
class Object;

struct SpawnInfo
{
	Scene* scene = nullptr;
	MainBoxUI* box = nullptr;
	Object* target = nullptr;
	Vec2 pos;
	Vec2 velocity;
	BulletClip clip = BulletClip::Free;
};
