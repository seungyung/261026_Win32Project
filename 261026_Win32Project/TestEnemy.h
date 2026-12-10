#pragma once
#include "Enemy.h"

class TestEnemy : public Enemy
{
public:
	void Render(HDC hdc) override;
};

