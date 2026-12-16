#include "pch.h"
#include "RewardScene.h"
#include "MapManager.h"
#include "Animator.h"

void RewardScene::Init()
{
    SetHighResolution(true);

    m_state = RewardState::Closed;

    m_chest = StageUI::CreateChest({ WINDOW_WIDTH / 2.f, 120.f });

    m_typer.Start(CLOSED_LINES);
}

void RewardScene::OnUpdate()
{
    m_typer.Update(fDT);

    m_chest->ComponentUpdate();

    HandleInput();
}

void RewardScene::OnRender(HDC hdc)
{
    StageUI::DrawRoomBackground(hdc, L"TREASURE");

    m_chest->ComponentRender(hdc);

    StageUI::DrawDialog(hdc, m_typer);
    StageUI::DrawContinueMark(hdc, m_typer);

    const CharacterStats& stats = GET_SINGLE(MapManager)->GetPlayerStats();

    StageUI::DrawStatusBar(hdc, stats.hp, stats.maxHp);

    DrawFooter(hdc);
}

void RewardScene::HandleInput()
{
    // 대화 출력 중에는 상자 열기 및 스테이지 이동을 제한하고 스킵만 허용
    if (!m_typer.IsDone())
    {
        // Enter를 누르면 남은 대사를 즉시 출력
        if (GET_KEYDOWN(Key::ENTER))
        {
            m_typer.Skip();
        }

        return;
    }

    // 상자가 닫혀 있다면 상자 열기 입력 처리
    if (m_state == RewardState::Closed)
    {
        HandleClosedInput();
    }
    // 상자를 열었다면 보상 확인 후 다음 스테이지 진행 입력 처리
    else
    {
        HandleResultInput();
    }
}

void RewardScene::HandleClosedInput()
{
    // 결정 키를 누르지 않았다면 상자가 닫힌 상태 유지
    if (!GET_KEYDOWN(Key::ENTER))
        return;

    Animator* animator = m_chest->GetComponent<Animator>();

    animator->Play(L"Open");

    ClaimArtifact();

    m_state = RewardState::Result;
}

void RewardScene::HandleResultInput()
{
    // 보상 확인 후 Enter를 누르면 현재 스테이지 종료
    if (GET_KEYDOWN(Key::ENTER))
    {
        GET_SINGLE(MapManager)->CompleteStage();
    }
}

void RewardScene::ClaimArtifact()
{
    const Artifact* item = GET_SINGLE(MapManager)->ClaimReward();

    // 획득할 수 있는 유물이 없다면 빈 상자 대사 출력
    if (item == nullptr)
    {
        m_typer.Start({ L"* 상자가 비어 있다." });
        return;
    }

    const CharacterStats& stats = GET_SINGLE(MapManager)->GetPlayerStats();

    m_typer.Start({
        std::format(L"* [{}] 획득!", item->GetName()),
        L"* " + item->GetDescription(),
        std::format(L"* 공격력 {}   방어력 {:.1f}   최대 HP {}",
            stats.atk, stats.def, stats.maxHp)
    });
}

void RewardScene::DrawFooter(HDC hdc) const
{
    wstring guide = L"Enter 상자 열기";

    // 대화 출력 중에는 스킵 안내 표시
    if (!m_typer.IsDone())
    {
        guide = L"Enter 건너뛰기";
    }
    // 보상 결과까지 출력되었다면 진행 안내 표시
    else if (m_state == RewardState::Result)
    {
        guide = L"Enter 계속";
    }

    StageUI::DrawGuide(hdc, guide);
}