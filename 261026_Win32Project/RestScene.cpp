#include "pch.h"
#include "RestScene.h"
#include "MapManager.h"

void RestScene::Init()
{
	SetHighResolution(true);
	m_state = RestState::Ready;
	m_selectedIndex = 0;
	m_fireTime = 0.f;
	m_typer.Start(READY_LINES);
}

void RestScene::OnUpdate()
{
	m_typer.Update(fDT);
	m_fireTime += fDT;
	HandleInput();
}

void RestScene::OnRender(HDC hdc)
{
	StageUI::DrawBackground(hdc);
	StageUI::DrawRoomName(hdc, L"REST");
	StageUI::DrawCampfire(hdc, FIRE_POS, m_fireTime);
	StageUI::DrawDialog(hdc, m_typer);

	// 대사를 다 읽으면 선택지, 결과에서는 계속 표시
	if (m_state == RestState::Ready)
	{
		if (m_typer.IsDone())
			StageUI::DrawChoices(hdc, OPTION_NAMES, OPTION_COUNT, m_selectedIndex);
	}
	else
	{
		StageUI::DrawContinueMark(hdc, m_typer);
	}

	const CharacterStats& stats = GET_SINGLE(MapManager)->GetPlayerStats();
	StageUI::DrawStatusBar(hdc, stats.hp, stats.maxHp);
	DrawFooter(hdc);
}

void RestScene::HandleInput()
{
	// 글자가 나오는 중에 결정 키를 누르면 끝까지 한 번에 출력
	if (!m_typer.IsDone())
	{
		if (StageUI::IsConfirmDown())
			m_typer.Skip();
		return;
	}

	if (m_state == RestState::Ready)
		HandleReadyInput();
	else
		HandleRestedInput();
}

void RestScene::HandleReadyInput()
{
	StageUI::MoveChoice(m_selectedIndex, OPTION_COUNT);

	if (!StageUI::IsConfirmDown())
		return;

	if (m_selectedIndex == 0)
	{
		RecoverPlayer();
		m_typer.Start(REST_LINES);
	}
	else
	{
		m_typer.Start(LEAVE_LINES);
	}

	m_state = RestState::Rested;
}

void RestScene::HandleRestedInput()
{
	if (StageUI::IsConfirmDown())
		GET_SINGLE(MapManager)->CompleteStage();
}

void RestScene::RecoverPlayer()
{
	GET_SINGLE(MapManager)->RecoverPlayer();
}

void RestScene::DrawFooter(HDC hdc) const
{
	wstring guide = L"A / D 선택      Enter 결정";
	if (m_state == RestState::Rested)
		guide = L"Enter 계속";
	StageUI::DrawGuide(hdc, guide);
}
