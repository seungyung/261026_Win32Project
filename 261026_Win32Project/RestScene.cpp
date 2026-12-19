#include "pch.h"
#include "RestScene.h"
#include "MapManager.h"
#include "SoundManager.h"

void RestScene::Init()
{
    GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\BGM\\BGM_Rest.ogg");

    SetHighResolution(true);

    m_state = RestState::Ready;
    m_selectedIndex = 0;

    m_campfire = StageUI::CreateCampfire({ WINDOW_WIDTH / 2.f, 150.f });

    m_typer.Start(READY_LINES);
}

void RestScene::OnUpdate()
{
    m_typer.Update(fDT);

    m_campfire->ComponentUpdate();

    HandleInput();
}

void RestScene::OnRender(HDC hdc)
{
    StageUI::DrawRoomBackground(hdc, L"휴식방");

    m_campfire->ComponentRender(hdc);

    StageUI::DrawDialog(hdc, m_typer);

    // 휴식 여부를 선택하는 상태
    if (m_state == RestState::Ready)
    {
        // 대화 출력이 완료되면 선택지 표시
        if (m_typer.IsDone())
        {
            StageUI::DrawChoices(hdc, OPTION_NAMES, OPTION_COUNT, m_selectedIndex);
        }
    }
    
    // 선택을 완료했다면 계속 표시 출력
    else
    {
        StageUI::DrawContinueMark(hdc, m_typer);
    }

    const Status& stats = GET_SINGLE(MapManager)->GetPlayerStats();

    StageUI::DrawStatusBar(hdc, static_cast<int>(std::ceil(stats.hp)), stats.GetMaxHp());

    DrawFooter(hdc);
}

void RestScene::HandleInput()
{
    // 대화 출력 중에는 선택지 입력을 제한하고 스킵만 허용
    if (!m_typer.IsDone())
    {
        // Enter를 누르면 남은 대사를 즉시 출력
        if (GET_KEYDOWN(Key::ENTER))
        {
            m_typer.Skip();
        }

        return;
    }

    // 휴식 여부를 선택하는 상태라면 선택지 입력 처리
    if (m_state == RestState::Ready)
    {
        HandleReadyInput();
    }
    // 선택 결과를 확인하는 상태라면 다음 스테이지 진행 입력 처리
    else
    {
        HandleRestedInput();
    }
}

void RestScene::HandleReadyInput()
{
    int previousIndex = m_selectedIndex;
    StageUI::MoveChoice(m_selectedIndex, OPTION_COUNT);
    if (previousIndex != m_selectedIndex)
        GET_SINGLE(SoundManager)->Play("UI_Move");

    // 결정 키를 누르지 않았다면 선택 상태 유지
    if (!GET_KEYDOWN(Key::ENTER))
        return;

    // 휴식을 선택했다면 체력 회복 후 결과 대사 출력
    if (m_selectedIndex == 0)
    {
        MapManager* map = GET_SINGLE(MapManager);
        float previousHp = map->GetPlayerStats().hp;
        map->RecoverPlayer();
        GET_SINGLE(SoundManager)->Play(map->GetPlayerStats().hp > previousHp ? "Player_Heal" : "UI_Confirm");

        m_typer.Start(REST_LINES);
    }
    // 떠나기를 선택했다면 체력 회복 없이 결과 대사 출력
    else
    {
        GET_SINGLE(SoundManager)->Play("UI_Confirm");
        m_typer.Start(LEAVE_LINES);
    }

    m_state = RestState::Rested;
}

void RestScene::HandleRestedInput()
{
    // 결과 대사를 확인하고 Enter를 누르면 현재 스테이지 종료
    if (GET_KEYDOWN(Key::ENTER))
    {
        GET_SINGLE(SoundManager)->Play("UI_Confirm");
        GET_SINGLE(MapManager)->CompleteStage();
    }
}

void RestScene::DrawFooter(HDC hdc) const
{
    wstring guide = L"A / D 선택      Enter 결정";

    // 대화 출력 중에는 스킵 안내 표시
    if (!m_typer.IsDone())
    {
        guide = L"Enter 건너뛰기";
    }
    // 선택 결과까지 출력되었다면 진행 안내 표시
    else if (m_state == RestState::Rested)
    {
        guide = L"Enter 계속";
    }

    StageUI::DrawGuide(hdc, guide);
}
