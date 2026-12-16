#pragma once
#include "MapData.h"
#include "CharacterStats.h"
#include "Artifact.h"

class MapManager
{
	DECLARE_SINGLE(MapManager)
public:
	void StartRun();
	void CompleteStage();
	void FailRun();

	const Artifact* ClaimReward();
	const CharacterStats& GetPlayerStats() const { return m_playerStats; }
	void SavePlayerHp(int hp) { m_playerStats.hp = hp; }
	void RecoverPlayer() { m_playerStats.hp = m_playerStats.maxHp; }

public:
	const CycleConfig& GetCurrentCycleConfig() const;
	const Cycle& GetCurrentCycle() const;
	const StageNode& GetCurrentStage() const;
	int GetCycleIndex() const { return m_cycleIndex; }
	int GetStageIndex() const { return m_stageIndex; }
	wstring GetProgressText() const;

private:
	vector<CycleConfig> CreateCycleConfigs() const;
	void EnterCurrentStage();
	bool AdvanceStage();
	static wstring GetSceneName(StageType type);

private:
	vector<CycleConfig> m_cycleConfigs;
	GameMap m_map;
	CharacterStats m_playerStats;
	vector<std::unique_ptr<Artifact>> m_rewardPool;
	vector<std::unique_ptr<Artifact>> m_artifacts;
	int m_cycleIndex = 0;
	int m_stageIndex = 0;
};
