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

	// 대사
	vector<wstring> CLOSED_LINES =
	{
		L"* 전투가 끝난 자리에 낡은 상자가 놓여 있다."
	};

	// 레이아웃
	Vec2 CHEST_POS = { WINDOW_WIDTH / 2, 120 };

public:
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	void HandleInput();
	void HandleClosedInput();
	void HandleResultInput();
	void ClaimArtifact();

	void DrawFooter(HDC hdc) const;

private:
	RewardState m_state = RewardState::Closed;
	float m_chestTime = 0.f;
	DialogTyper m_typer;
};
