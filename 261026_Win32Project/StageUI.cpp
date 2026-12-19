#include "pch.h"
#include "StageUI.h"
#include "Animator.h"
#include "Object.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "Artifact.h"

void DialogTyper::Start(const vector<wstring>& lines)
{
    m_lines = lines;
    m_totalCount = 0;
    
    for (const wstring& line : lines)
    {
        m_totalCount += static_cast<int>(line.length());
    }
    
    m_visibleCount = 0;
    m_timer = 0.f;
    m_blinkTimer = 0.f;
}

void DialogTyper::Update(float deltaTime)
{
    if (IsDone())
    {
        m_blinkTimer += deltaTime;
        
        if (m_blinkTimer >= 0.8f)
            m_blinkTimer = std::fmod(m_blinkTimer, 0.8f);
        
        return;
    }
    
    m_timer += deltaTime;
    
    while (m_timer >= 0.035f && !IsDone())
    {
        m_timer -= 0.035f;
        m_visibleCount++;
    }
}

void DialogTyper::Skip()
{
    m_visibleCount = m_totalCount;
    m_timer = 0.f;
    m_blinkTimer = 0.f;
}

wstring DialogTyper::GetVisibleLine(int index) const
{
    if (index < 0 || index >= GetLineCount())
        return L"";
    
    const wstring& line = m_lines[index];
    
    if (IsDone())
        return line;
    
    int remain = m_visibleCount;
    
    for (int i = 0; i < index; i++)
        remain -= static_cast<int>(m_lines[i].length());
    
    if (remain <= 0)
        return L"";
    
    if (remain >= line.length())
        return line;

    return line.substr(0, remain);
}

void StageUI::DrawRoomBackground(HDC hdc, const wstring& name)
{
    Utils::DrawAlpha(hdc, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f },
       { WINDOW_WIDTH, WINDOW_HEIGHT }, RGB(0, 0, 0), 255);

    Utils::DrawTextFont(hdc, { 116, 13 }, { 200, 20 },
        name, RGB(128, 128, 128), FontType::SUBTITLE,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

void StageUI::DrawDialog(HDC hdc, const DialogTyper& typer)
{
    Vec2 center = {320.f, 245.f};
    Utils::DrawAlpha(hdc, center, { 592, 110 }, RGB(255, 255, 255), 255);
    Utils::DrawAlpha(hdc, center, { 586, 104 }, RGB(0, 0, 0), 255);
    
    for (int i = 0; i < typer.GetLineCount(); i++)
    {
        float y = 210.f + i * 24.f;
        
        Utils::DrawTextFont(hdc, { center.x, y}, { 552, 20 },
            typer.GetVisibleLine(i), RGB(255, 255, 255), FontType::DIALOG,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
}

void StageUI::DrawChoices(HDC hdc, const wstring* names, int count, int selectedIndex)
{
    if (names == nullptr || count <= 0)
        return;
    
    Texture* heart = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");
    
    for (int i = 0; i < count; i++)
    {
        float x = 84.f + i * 240.f;
        bool selected = i == selectedIndex;
        
        if (selected && heart)
        {
            Vec2 size = { static_cast<float>(heart->GetWidth()), 
                        static_cast<float>(heart->GetHeight()) };
            
            Utils::DrawTexture(hdc, heart, { x - 22.f + size.x / 2, 280.f}, size);
        }
        
        COLORREF color = selected ? RGB(255, 216, 0) : RGB(255, 255, 255);
        
        Utils::DrawTextFont(hdc, { x + 100.f, 280.f }, { 200, 20 }, 
            names[i], color, FontType::DIALOG,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
}

void StageUI::DrawContinueMark(HDC hdc, const DialogTyper& typer)
{
    if (!typer.IsDone() || !typer.IsBlinking())
        return;
    
    Utils::DrawAlpha(hdc, { 599, 283 }, { 6, 6 }, RGB(255, 255, 255), 255);
}

void StageUI::DrawStatusBar(HDC hdc, int hp, int maxHp)
{
    Utils::DrawTextFont(hdc, { 246, 322 }, { 28, 20 },
        L"HP", RGB(255, 255, 255), FontType::NAME,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    maxHp = std::max(maxHp, 0);
    hp = std::clamp(hp, 0, maxHp);

    float maxW = std::min(maxHp * 2.f, 200.f);
    float hpW = maxHp > 0 ? maxW * hp / maxHp : 0.f;

    if (maxW > 0)
        Utils::DrawAlpha(hdc, { 260.f + maxW / 2, 322 }, { maxW, 12 }, RGB(192, 0, 0), 255);

    if (hpW > 0)
        Utils::DrawAlpha(hdc, { 260.f + hpW / 2, 322 }, { hpW, 12 }, RGB(255, 216, 0), 255);

    wstring hpText = std::format(L"{} / {}", hp, maxHp);

    Utils::DrawTextFont(hdc, { 332.f + maxW, 322 }, { 120, 20 },
        hpText, RGB(255, 255, 255), FontType::NAME,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

void StageUI::DrawGuide(HDC hdc, const wstring& text)
{
    Utils::DrawTextFont(hdc, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT - 12.f },
        { WINDOW_WIDTH - 48.f, 20 }, text, RGB(128, 128, 128), FontType::SUBTITLE,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

// std::unique_ptr<Object> StageUI::CreateChest(Vec2 pos)
// {
//     auto chest = std::make_unique<Object>();
//
//     chest->SetPos({ pos.x, pos.y - 18.f });
//     chest->SetSize({ 96, 96 });
//
//     Animator* animator = chest->AddComponent<Animator>();
//
//     // 0~5: 상자 반짝임
//     Animation* idle = animator->AddAnimation(
//         L"Idle", L"ChestSheet",
//         { 0, 0 }, { 16, 16 }, { 16, 0 },
//         6, 1.f / 12.f, false);
//
//     // 반짝임 이후 마지막 프레임 유지
//     Animation* wait = animator->AddAnimation(
//         L"Wait", L"ChestSheet",
//         { 80, 0 }, { 16, 16 }, { 0, 0 },
//         1, 1.9f, false);
//
//     // 6~11: 상자 열림
//     Animation* open = animator->AddAnimation(
//         L"Open", L"ChestSheet",
//         { 96, 0 }, { 16, 16 }, { 16, 0 },
//         6, 1.f / 12.f, false);
//
//     // 12~19: 보상 빛 반복
//     animator->AddAnimation(
//         L"Glow", L"ChestSheet",
//         { 192, 0 }, { 16, 16 }, { 16, 0 },
//         8, 1.f / 12.f);
//
//     if (idle)
//     {
//         idle->SetEndEvent([animator]()
//         {
//             animator->Play(L"Wait");
//         });
//     }
//
//     if (wait)
//     {
//         wait->SetEndEvent([animator]()
//         {
//             animator->Play(L"Idle");
//         });
//     }
//
//     if (open)
//     {
//         open->SetEndEvent([animator]()
//         {
//             animator->Play(L"Glow");
//         });
//     }
//
//     animator->Play(L"Idle");
//
//     return chest;
// }

std::unique_ptr<Object> StageUI::CreateCampfire(Vec2 pos)
{
    auto campfire = std::make_unique<Object>();

    campfire->SetPos({ pos.x, pos.y - 45.f });
    campfire->SetSize({ 144, 144 });

    Animator* animator = campfire->AddComponent<Animator>();

    animator->AddAnimation(
        L"Idle", L"CampfireSheet",
        { 0, 0 }, { 24, 24 }, { 24, 0 },
        16, 1.f / 16.f);

    animator->Play(L"Idle");

    return campfire;
}

void StageUI::MoveChoice(int& selectedIndex, int count)
{
    if (count <= 0)
        return;

    selectedIndex = std::clamp(selectedIndex, 0, count - 1);

    if (GET_KEYDOWN(Key::A))
        selectedIndex = std::max(selectedIndex - 1, 0);
    else if (GET_KEYDOWN(Key::D))
        selectedIndex = std::min(selectedIndex + 1, count - 1);
}

void StageUI::DrawArtifactReward(HDC hdc, const Artifact& artifact, Vec2 pos, Vec2 size)
{
    Utils::DrawAlpha(hdc, { 320.f, 210.f }, { 580, 120 }, RGB(255, 255, 255), 255);
    Utils::DrawAlpha(hdc, { 320.f, 210.f }, { 574, 114 }, RGB(0, 0, 0), 255);

    DrawArtifactIcon(hdc, artifact, { 70.f, 210.f }, { 48, 48 });
    
    Utils::DrawTextFont(hdc, { 352.f, 178.f }, { 484, 20 },
        std::format(L"{} 획득!", artifact.GetName()), RGB(255, 216, 0), FontType::DIALOG,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    Utils::DrawTextFont(hdc, { 352.f, 202.f }, { 484, 20 },
        L"효과: " + effect, RGB(255, 255, 255), FontType::DIALOG,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    Utils::DrawTextFont(hdc, { 352.f, 226.f }, { 484, 20 },
        L"설명: " + artifact.GetDescription(), RGB(255, 255, 255), FontType::DIALOG,
        DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    Utils::DrawTextFont(hdc, { 554.f, 252.f }, { 80, 20 },
        L"[Enter]", RGB(128, 128, 128), FontType::SUBTITLE,
        DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}
}

void StageUI::DrawArtifactIcon(HDC hdc, const Artifact& artifact, Vec2 pos, Vec2 size)
{
    Texture* icon = GET_SINGLE(ResourceManager)->GetTexture(artifact.GetIconKey());
    
    if (icon != nullptr)
        Utils::DrawTexture(hdc, icon, pos, size);
}


