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
	virtual ~Enemy() = default;
public:
	virtual wstring GetName() const = 0;
};

