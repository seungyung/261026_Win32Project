#include "pch.h"
#include "Dummy.h"
#include "BattleSettings.h"

void Dummy::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, Layout::DEFAULT_ENEMY_POS, Layout::DEFAULT_ENEMY_SIZE);
}
