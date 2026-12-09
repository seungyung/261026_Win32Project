#include "pch.h"
#include "EventScene.h"
#include "MapManager.h"

void EventScene::Init()
{
	SetHighResolution(true);
	m_state = EventState::Select;
	m_selectedIndex = 0;
	m_isRewarded = false;
	m_typer.Start(STORY_LINES);
}

void EventScene::OnUpdate()
{
	m_typer.Update(fDT);
	HandleInput();
}

void EventScene::OnRender(HDC hdc)
{
	StageUI::DrawBackground(hdc);
	StageUI::DrawRoomName(hdc, L"EVENT");
	StageUI::DrawChest(hdc, CHEST_POS, m_isRewarded);
	StageUI::DrawDialog(hdc, m_typer);

	// 이야기를 다 읽으면 선택지, 결과에서는 계속 표시
	if (m_state == EventState::Select)
	{
		if (m_typer.IsDone())
			StageUI::DrawChoices(hdc, OPTION_NAMES, OPTION_COUNT, m_selectedIndex);
	}
	else
	{
		StageUI::DrawContinueMark(hdc, m_typer);
	}

	StageUI::DrawStatusBar(hdc, TEMP_HP, TEMP_MAX_HP);
	DrawFooter(hdc);
}

void EventScene::HandleInput()
{
	// 글자가 나오는 중에 결정 키를 누르면 끝까지 한 번에 출력
	if (!m_typer.IsDone())
	{
		if (StageUI::IsConfirmDown())
			m_typer.Skip();
		return;
	}

	if (m_state == EventState::Select)
		HandleSelectInput();
	else
		HandleResultInput();
}

void EventScene::HandleSelectInput()
{
	StageUI::MoveChoice(m_selectedIndex, OPTION_COUNT);

	if (!StageUI::IsConfirmDown())
		return;

	if (m_selectedIndex == 0)
		HandleRiskChoice();
	else
		HandlePassChoice();

	m_state = EventState::Result;
}

void EventScene::HandleResultInput()
{
	if (StageUI::IsConfirmDown())
		GET_SINGLE(MapManager)->CompleteStage();
}

void EventScene::HandleRiskChoice()
{
	// todo: 이벤트 보상 / 패널티 반영
	m_isRewarded = true;
	m_typer.Start(REWARD_LINES);
}

void EventScene::HandlePassChoice()
{
	m_isRewarded = false;
	m_typer.Start(PASS_LINES);
}

void EventScene::DrawFooter(HDC hdc) const
{
	wstring guide = L"A / D 선택      Enter 결정";
	if (m_state == EventState::Result)
		guide = L"Enter 계속";
	StageUI::DrawGuide(hdc, guide);
}
