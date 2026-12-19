#include "pch.h"
#include "MapManager.h"
#include "MapGenerator.h"
#include "SceneManager.h"
#include "Dagger.h"
#include "Berserker.h"
#include "GlassCannon.h"
#include "Reduction.h"
#include "SecondHeart.h"

void MapManager::StartRun()
{
	m_playerStats = {};
	m_artifacts.clear();
	m_rewardPool.clear();
	m_rewardPool.push_back(std::make_unique<Reduction>());
	m_rewardPool.push_back(std::make_unique<Dagger>());
	m_rewardPool.push_back(std::make_unique<GlassCannon>());
	m_rewardPool.push_back(std::make_unique<SecondHeart>());
	m_rewardPool.push_back(std::make_unique<Berserker>());
	m_rewardPool.push_back(std::make_unique<ProGamer>());
	m_rewardPool.push_back(std::make_unique<FinalStrike>());
	MapGenerator::Shuffle(m_rewardPool);

	m_cycleConfigs = CreateCycleConfigs();

	m_map.clear();
	for (const CycleConfig& config : m_cycleConfigs)
		m_map.push_back(MapGenerator::CreateCycle(config));

	m_cycleIndex = 0;
	m_stageIndex = 0;
	EnterCurrentStage();
}

const Artifact* MapManager::ClaimReward()
{
	if (m_map.empty() || m_rewardPool.empty())
		return nullptr;

	StageNode& stage = m_map[m_cycleIndex][m_stageIndex];
	if (stage.rewardClaimed)
		return nullptr;
	
	if (stage.type != StageType::Battle && 
		stage.type != StageType::MiniBoss && 
		stage.type != StageType::Boss)
		return nullptr;

	m_artifacts.push_back(std::move(m_rewardPool.back()));
	m_rewardPool.pop_back();
	
	Artifact* artifact = m_artifacts.back().get();
	artifact->OnAcquire(m_playerStats);
	
	stage.rewardClaimed = true;
	
	return artifact;
}

Status MapManager::GetAttackStats(const ArtifactContext& context) const
{
	Status stats = m_playerStats;
	for (const auto& artifact : m_artifacts)
		artifact->UpdateCondition(stats, context);
	return stats;
}

void MapManager::CompleteStage()
{
	if (!AdvanceStage())
	{
		// todo: 클리어 씬이 생기면 교체
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
		return;
	}
	EnterCurrentStage();
}


void MapManager::FailRun()
{
	// todo: 게임 오버 씬이 생기면 교체
	GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

const CycleConfig& MapManager::GetCurrentCycleConfig() const
{
	return m_cycleConfigs[m_cycleIndex];
}

const Cycle& MapManager::GetCurrentCycle() const
{
	return m_map[m_cycleIndex];
}

const StageNode& MapManager::GetCurrentStage() const
{
	return GetCurrentCycle()[m_stageIndex];
}

wstring MapManager::GetProgressText() const
{
	return std::format(L"{} - {}층", GetCurrentCycleConfig().name, m_stageIndex + 1);
}

vector<CycleConfig> MapManager::CreateCycleConfigs() const
{
	CycleConfig act1;
	act1.name = L"1막";
	act1.cycle = CycleType::Normal;
	act1.normalEnemy = { 0, 1, 2 };
	act1.miniBoss = { 0, 1 };
	act1.boss = 0;

	CycleConfig finalAct;
	finalAct.name = L"최종막";
	finalAct.cycle = CycleType::Final;
	finalAct.normalEnemy = { 0, 1, 2 };
	finalAct.boss = 0;

	vector<CycleConfig> configs;
	configs.push_back(act1);
	configs.push_back(finalAct);
	return configs;
}

void MapManager::EnterCurrentStage()
{
	GET_SINGLE(SceneManager)->LoadScene(GetSceneName(GetCurrentStage().type));
}

bool MapManager::AdvanceStage()
{
	m_stageIndex++;
	if (m_stageIndex < (int)GetCurrentCycle().size())
		return true;

	m_stageIndex = 0;
	m_cycleIndex++;
	if (m_cycleIndex < (int)m_map.size())
		return true;

	m_cycleIndex = (int)m_map.size() - 1;
	return false;
}

wstring MapManager::GetSceneName(StageType type)
{
	switch (type)
	{
		case StageType::Battle:
		case StageType::MiniBoss:
		case StageType::Boss:
			return L"Battle";
		case StageType::Rest:
			return L"Rest";
	}
	return L"Battle";
}
