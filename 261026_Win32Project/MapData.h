#pragma once
#include "pch.h"

struct StageRule
{
	std::vector<StageType> candidates;
};

struct CycleConfig
{
	wstring name;
	CycleType cycle = CycleType::Normal;
	std::vector<int> normalEnemy;
	std::vector<int> miniBoss;
	std::vector<int> events;
	int boss = 0;
};

struct StageNode
{
	StageType type = StageType::Battle;
	int contentId = -1;
};

using Cycle = vector<StageNode>;
using GameMap = vector<Cycle>;