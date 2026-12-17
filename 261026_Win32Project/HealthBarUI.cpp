#include "pch.h"
#include "HealthBarUI.h"
#include "Player.h"
#include "BattleSettings.h"

HealthBarUI::HealthBarUI()
{
}

void HealthBarUI::Update()
{
}

void HealthBarUI::Render(HDC hdc)
{
	if (m_player == nullptr) return;

	int hp = m_player->GetHp();
	int maxHp = m_player->GetMaxHp();

	wstring hpLabel = L"HP";
	Utils::DrawTextColor(hdc, Layout::HP_TEXT_POS, hpLabel, Colors::White);
	{
		GDISelector pen(hdc, PenType::DarkRed);
		GDISelector brush(hdc, BrushType::DarkRed);
		Utils::DrawRect(hdc, Layout::HPBAR_POS, Layout::HPBAR_SIZE);
	}

	float hpRatio = (float)hp / (float)maxHp;
	Vec2 fillSize = { Layout::HPBAR_SIZE.x * hpRatio, Layout::HPBAR_SIZE.y };
	Vec2 fillPos = { Layout::HPFILL_START_X + fillSize.x / 2.f, Layout::HPBAR_POS.y };
	if (hpRatio > 0.f)
	{
		GDISelector pen(hdc, PenType::Yellow1);
		GDISelector brush(hdc, BrushType::Yellow);
		Utils::DrawRect(hdc, fillPos, fillSize);
	}

	wstring hpInfo = std::format(L"{} / {}", hp, maxHp);
	// HP bar right side: "20 / 20"
	Utils::DrawTextColor(hdc, Layout::HPBAR_TEXT_POS, hpInfo, Colors::White);
}
