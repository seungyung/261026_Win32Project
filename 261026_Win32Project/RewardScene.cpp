#include "pch.h"
#include "RewardScene.h"
#include "MapManager.h"

void RewardScene::Init()
{
	SetHighResolution(true);
	m_state = RewardState::Closed;
	m_hp = TEMP_HP;
	m_maxHp = TEMP_MAX_HP;
	m_typer.Start(CLOSED_LINES);
}

void RewardScene::OnUpdate()
{
	m_typer.Update(fDT);
	HandleInput();
}

void RewardScene::OnRender(HDC hdc)
{
	bool isOpen = (m_state == RewardState::Result);

	StageUI::DrawBackground(hdc);
	StageUI::DrawRoomName(hdc, L"TREASURE");
	StageUI::DrawChest(hdc, CHEST_POS, isOpen);
	StageUI::DrawDialog(hdc, m_typer);
	StageUI::DrawContinueMark(hdc, m_typer);
	StageUI::DrawStatusBar(hdc, m_hp, m_maxHp);
	DrawFooter(hdc);
}

void RewardScene::HandleInput()
{
	// 글자가 나오는 중에 결정 키를 누르면 끝까지 한 번에 출력
	if (!m_typer.IsDone())
	{
		if (StageUI::IsConfirmDown())
			m_typer.Skip();
		return;
	}

	if (m_state == RewardState::Closed)
		HandleClosedInput();
	else
		HandleResultInput();
}

void RewardScene::HandleClosedInput()
{
	if (!StageUI::IsConfirmDown())
		return;

	// 상자를 열면 바로 보상 획득
	ApplyHealthReward();
	m_state = RewardState::Result;
}

void RewardScene::HandleResultInput()
{
	if (StageUI::IsConfirmDown())
		GET_SINGLE(MapManager)->CompleteStage();
}

void RewardScene::ApplyHealthReward()
{
	// todo: 플레이어 스탯 저장소가 생기면 실제 최대 체력에 반영
	m_maxHp += HEALTH_REWARD_AMOUNT;
	m_hp += HEALTH_REWARD_AMOUNT;

	vector<wstring> lines =
	{
		L"* 상자 안에서 붉은 결정을 발견했다.",
		std::format(L"* 최대 HP가 {} 올랐다!", HEALTH_REWARD_AMOUNT)
	};
	m_typer.Start(lines);
}

void RewardScene::DrawFooter(HDC hdc) const
{
	wstring guide = L"Enter 상자 열기";
	if (m_state == RewardState::Result)
		guide = L"Enter 계속";
	StageUI::DrawGuide(hdc, guide);
}
