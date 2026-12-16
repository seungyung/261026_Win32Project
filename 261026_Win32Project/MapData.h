#pragma once
#include "pch.h"

struct CycleConfig
{
	wstring name;
	CycleType cycle = CycleType::Normal;
	std::vector<int> normalEnemy;
	std::vector<int> miniBoss;
	int boss = 0;
};

struct StageNode
{
	StageType type = StageType::Battle;
	int contentId = -1;
	bool rewardClaimed = false;
};

using Cycle = vector<StageNode>;
using GameMap = vector<Cycle>;