#include "pch.h"
#include "HealthBarUI.h"
#include "Character.h"
#include "BattleSettings.h"

using std::format;

HealthBarUI::HealthBarUI(Character* target) : m_target(target)
{
}

void HealthBarUI::Update()
{
}

void HealthBarUI::Render(HDC hdc)
{
	if (m_target == nullptr) return;

	float hp = m_target->GetHp();
	float maxHp = m_target->GetMaxHp();
	Vec2 pos = GetPos();
	Vec2 size = GetSize();
	float left = pos.x - size.x / 2.f;
	float right = pos.x + size.x / 2.f;

	if (m_showText)
	{
		wstring hpLabel = L"HP";
		Vec2 labelPos = { left - Layout::HPBAR_TEXT_GAP - Layout::HP_TEXT_SIZE.x, pos.y - Layout::HP_TEXT_SIZE.y / 2.f };
		Utils::DrawTextColor(hdc, labelPos, hpLabel, Colors::White);
	}
	{
		GDISelector pen(hdc, PenType::DarkRed);
		GDISelector brush(hdc, BrushType::DarkRed);
		Utils::DrawRect(hdc, pos, size);
	}

	float hpRatio = hp / maxHp;
	Vec2 fillSize = { size.x * hpRatio, size.y };
	Vec2 fillPos = { left + fillSize.x / 2.f, pos.y };
	if (hpRatio > 0.f)
	{
		GDISelector pen(hdc, m_fillPen);
		GDISelector brush(hdc, m_fillBrush);
		Utils::DrawRect(hdc, fillPos, fillSize);
	}

	if (m_showText)
	{
		wstring hpInfo = format(L"{} / {}", hp, maxHp);
		// HP bar right side: "20 / 20"
		Vec2 infoPos = { right + Layout::HPBAR_TEXT_GAP, pos.y - Layout::HPBAR_TEXT_SIZE.y / 2.f };
		Utils::DrawTextColor(hdc, infoPos, hpInfo, Colors::White);
	}
}
