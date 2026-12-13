#include "pch.h"
#include "TestEnemy.h"
#include "BattleSettings.h"

void TestEnemy::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, Layout::DEFAULT_ENEMY_POS, Layout::DEFAULT_ENEMY_SIZE);
}
