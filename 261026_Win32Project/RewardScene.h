#pragma once
#include "Scene.h"
#include "StageUI.h"

class RewardScene : public Scene
{
private:
	enum class RewardState
	{
		Closed,     // 상자가 닫혀 있는 상태
		Result      // 상자를 열고 보상을 확인하는 상태
	};

	// 대사
	vector<wstring> CLOSED_LINES =
	{
		L"* 전투가 끝난 자리에 낡은 상자가 놓여 있다."
	};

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

	DialogTyper m_typer;
	std::unique_ptr<Object> m_chest;
};