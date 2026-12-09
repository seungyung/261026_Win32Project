#include "pch.h"
#include "RestScene.h"
#include "MapManager.h"

void RestScene::Init()
{
	SetHighResolution(true);
	m_state = RestState::Ready;
	m_selectedIndex = 0;
	m_hp = TEMP_HP;
	m_maxHp = TEMP_MAX_HP;
	m_flickerTimer = 0.f;
	m_typer.Start(READY_LINES);
}

void RestScene::OnUpdate()
{
	m_typer.Update(fDT);
	UpdateFlicker();
	HandleInput();
}

void RestScene::OnRender(HDC hdc)
{
	bool isFlicker = m_flickerTimer >= FLICKER_INTERVAL;

	StageUI::DrawBackground(hdc);
	StageUI::DrawRoomName(hdc, L"REST");
	StageUI::DrawCampfire(hdc, FIRE_POS, isFlicker);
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

	StageUI::DrawStatusBar(hdc, m_hp, m_maxHp);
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
	// todo: 플레이어 스탯 저장소가 생기면 실제 체력에 반영
	m_hp = m_maxHp;
}

void RestScene::UpdateFlicker()
{
	m_flickerTimer += fDT;
	if (m_flickerTimer >= FLICKER_INTERVAL * 2)
		m_flickerTimer -= FLICKER_INTERVAL * 2;
}

void RestScene::DrawFooter(HDC hdc) const
{
	wstring guide = L"A / D 선택      Enter 결정";
	if (m_state == RestState::Rested)
		guide = L"Enter 계속";
	StageUI::DrawGuide(hdc, guide);
}
