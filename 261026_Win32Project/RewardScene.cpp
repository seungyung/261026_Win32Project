#include "pch.h"
#include "RewardScene.h"
#include "MapManager.h"

void RewardScene::Init()
{
	SetHighResolution(true);
	m_chestTime = 0.f;
	m_state = RewardState::Closed;
	m_typer.Start(CLOSED_LINES);
}

void RewardScene::OnUpdate()
{
	m_chestTime += fDT;
	m_typer.Update(fDT);
	HandleInput();
}

void RewardScene::OnRender(HDC hdc)
{
	bool isOpen = (m_state == RewardState::Result);

	StageUI::DrawBackground(hdc);
	StageUI::DrawRoomName(hdc, L"TREASURE");
	StageUI::DrawChest(hdc, CHEST_POS, isOpen, m_chestTime);
	StageUI::DrawDialog(hdc, m_typer);
	StageUI::DrawContinueMark(hdc, m_typer);
	const CharacterStats& stats = GET_SINGLE(MapManager)->GetPlayerStats();
	StageUI::DrawStatusBar(hdc, stats.hp, stats.maxHp);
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
	m_chestTime = 0.f;
	ClaimArtifact();
	m_state = RewardState::Result;
}

void RewardScene::HandleResultInput()
{
	if (StageUI::IsConfirmDown())
		GET_SINGLE(MapManager)->CompleteStage();
}

void RewardScene::ClaimArtifact()
{
	const Artifact* item = GET_SINGLE(MapManager)->ClaimReward();
	if (item == nullptr)
	{
		m_typer.Start({ L"* 상자가 비어 있다." });
		return;
	}

	const CharacterStats& stats = GET_SINGLE(MapManager)->GetPlayerStats();
	m_typer.Start({
		std::format(L"* [{}] 획득!", item->GetName()),
		L"* " + item->GetDescription(),
		std::format(L"* 공격력 {}   방어력 {:.1f}   최대 HP {}", stats.atk, stats.def, stats.maxHp)
	});
}

void RewardScene::DrawFooter(HDC hdc) const
{
	wstring guide = L"Enter 상자 열기";
	if (m_state == RewardState::Result)
		guide = L"Enter 계속";
	StageUI::DrawGuide(hdc, guide);
}
