#include "ButtonUI.h"
#include "ResourceManager.h"
#include "BattleSettings.h"

void ButtonUI::Render(HDC hdc)
{
	//Button Draw
	{
		GDISelector pen(hdc, m_isSelected ? PenType::Yellow2 : PenType::Orange2);
		GDISelector brush(hdc, BrushType::Hollow);
		Utils::DrawRect(hdc, GetPos(), GetSize());
	}

	if (m_isSelected)
	{
		Utils::DrawTextColorBox(hdc,
			GetPos() + Layout::BUTTON_ICONWITHTEXT_OFFSET,
			GetSize(),
			m_name,
			Colors::Yellow);

		GDISelector pen(hdc, PenType::Red);
		GDISelector brush(hdc, BrushType::Red);
		Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");
		Utils::DrawTexture(hdc, tex, GetPos() + Layout::BUTTON_ICON_OFFSET, Layout::DEFAULT_PLAYER_SIZE);
	}
	else
	{
		Utils::DrawTextColorBox(hdc,
			GetPos(),
			GetSize(),
			m_name,
			Colors::Yellow);
	}
}

void ButtonUI::Select()
{
	m_isSelected = true;

	if (OnSelected != nullptr)
		OnSelected();
}

void ButtonUI::Deselect()
{
	m_isSelected = false;
}
