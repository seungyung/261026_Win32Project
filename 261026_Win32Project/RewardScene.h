#pragma once
#include "Scene.h"
#include "StageUI.h"

class RewardScene : public Scene
{
private:
	enum class RewardState
	{
		Closed,   // 상자가 닫혀 있음
		Result    // 상자를 열어 보상을 획득함
	};

	// 보상 정보 (todo: 유물 시스템이 생기면 유물로 교체)
	int HEALTH_REWARD_AMOUNT = 10;

	// 대사
	vector<wstring> CLOSED_LINES =
	{
		L"* 전투가 끝난 자리에 낡은 상자가 놓여 있다."
	};

	// 레이아웃
	Vec2 CHEST_POS = { WINDOW_WIDTH / 2, 120 };

	// todo: 플레이어 스탯 저장소가 생기면 실제 체력으로 교체
	int TEMP_HP = 16;
	int TEMP_MAX_HP = 20;

public:
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	void HandleInput();
	void HandleClosedInput();
	void HandleResultInput();
	void ApplyHealthReward();

	void DrawFooter(HDC hdc) const;

private:
	RewardState m_state = RewardState::Closed;
	int m_hp = 0;
	int m_maxHp = 0;
	DialogTyper m_typer;
};
