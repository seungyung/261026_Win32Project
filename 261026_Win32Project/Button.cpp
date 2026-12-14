#include "Button.h"

void Button::Render(HDC hdc)
{
	GDISelector pen(hdc, m_isSelected ? PenType::Yellow2 : PenType::Orange2);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}