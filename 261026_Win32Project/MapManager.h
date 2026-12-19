#pragma once
#include "MapData.h"
#include "Status.h"
#include "Artifact.h"
#include "EnemyType.h"

class MapManager
{
	DECLARE_SINGLE(MapManager)
public:
	void StartRun();
	void CompleteStage();
	void FailRun();

	const Artifact* ClaimReward();
	Status GetAttackStats(const ArtifactContext& context) const;
	const Status& GetPlayerStats() const { return m_playerStats; }
	void SavePlayerHp(float hp) { m_playerStats.hp = hp; }
	void AddPlayerBaseStats(float atk, float def, int maxHp)
	{
		m_playerStats.AddBaseStats(atk, def, maxHp);
	}
	void RecoverPlayer() { m_playerStats.hp = m_playerStats.GetMaxHp(); }

public:
	const CycleConfig& GetCurrentCycleConfig() const;
	const Cycle& GetCurrentCycle() const;
	const StageNode& GetCurrentStage() const;
	int GetCycleIndex() const { return m_cycleIndex; }
	int GetStageIndex() const { return m_stageIndex; }
	wstring GetProgressText() const;
	wstring GetCurrentBgmPath() const;

private:
	vector<CycleConfig> CreateCycleConfigs() const;
	static wstring GetEnemyBgmPath(EnemyType enemy);
	void EnterCurrentStage();
	bool AdvanceStage();
	static wstring GetSceneName(StageType type);

private:
	vector<CycleConfig> m_cycleConfigs;
	GameMap m_map;
	Status m_playerStats;
	vector<std::unique_ptr<Artifact>> m_rewardPool;
	vector<std::unique_ptr<Artifact>> m_artifacts;
	int m_cycleIndex = 0;
	int m_stageIndex = 0;
};
