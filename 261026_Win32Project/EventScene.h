#pragma once
#include "Scene.h"
#include "StageUI.h"

class EventScene : public Scene
{
private:
	enum class EventState
	{
		Select,
		Result
	};

	// 선택지 정보
	static constexpr int OPTION_COUNT = 2;
	wstring OPTION_NAMES[OPTION_COUNT] =
	{
		L"상자를 연다",
		L"지나친다"
	};

	// 대사
	vector<wstring> STORY_LINES =
	{
		L"* 어두운 숲길 한가운데 낡은 상자가 놓여 있다.",
		L"* 자물쇠 틈으로 희미한 빛이 새어 나온다."
	};
	vector<wstring> REWARD_LINES =
	{
		L"* 상자를 열었다.",
		L"* 안에서 빛나는 금화를 손에 넣었다."
	};
	vector<wstring> PASS_LINES =
	{
		L"* 상자를 뒤로하고 다시 길을 걷는다."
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
	void HandleSelectInput();
	void HandleResultInput();
	void HandleRiskChoice();
	void HandlePassChoice();

	void DrawFooter(HDC hdc) const;

private:
	EventState m_state = EventState::Select;
	int m_selectedIndex = 0;
	bool m_isRewarded = false;
	DialogTyper m_typer;
};
