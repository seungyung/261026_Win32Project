#pragma once
#include "Character.h"
#include "BattleSettings.h"

class Enemy : public Character
{
public:
	Enemy()
	{
		SetPos(Layout::DEFAULT_ENEMY_POS);
		SetSize(Layout::DEFAULT_ENEMY_SIZE);
	}
//public:
	//virtual void Render(HDC hdc) = 0;
};

