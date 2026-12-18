#include "pch.h"
#include "Lancer.h"
#include "AimedFanPattern.h"
#include "BulletSpecs.h"

Lancer::Lancer() : Enemy(MAX_HP)
{
	AddAttack<AimedFanPattern>({ BulletSpecs::Spear() }, 5, 50.f, 110.f, 1.f);
}
void Lancer::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), GetSize());
	Vec2 half = GetSize() / 2.f;
	Utils::DrawLine(hdc, GetPos() + Vec2{ -half.x, half.y }, GetPos() + Vec2{ half.x, -half.y });
}
