#pragma once
#include "MapData.h"

class MapGenerator
{
public:
	static Cycle CreateCycle(const CycleConfig& config);

	template<typename T>
	static void Shuffle(vector<T>& list)
	{
		for (int i = (int)list.size() - 1; i > 0; i--)
		{
			int j = rand() % (i + 1);
			std::swap(list[i], list[j]);
		}
	}

private:
	static vector<StageType> GetStageRules(CycleType cycle);
	static vector<StageType> CreateNormalRules();
	static vector<StageType> CreateFinalRules();
};
