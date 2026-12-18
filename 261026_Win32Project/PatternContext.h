#pragma once

class Scene;
class MainBoxUI;
class Player;
class Enemy;

struct PatternContext
{
	Scene* scene = nullptr;
	MainBoxUI* box = nullptr;
	Player* player = nullptr;
	Enemy* enemy = nullptr;
};
