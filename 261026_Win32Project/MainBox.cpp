#include "pch.h"
#include "MainBox.h"

void MainBox::Update()
{
	float t = std::min(1.f, 10.f * fDT);
	SetPos(GetPos() + (m_targetPos - GetPos()) * t);
	SetSize(GetSize() + (m_targetSize - GetSize()) * t);
	if (IsArrived())
		SnapToTarget();
}
void MainBox::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White2);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}
bool MainBox::IsArrived()
{
	return (m_targetSize - GetSize()).Length() < 1.f
		&& (m_targetPos - GetPos()).Length() < 1.f;
}
RECT MainBox::GetInnerRect()
{
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	::InflateRect(&rt, -BORDER, -BORDER);
	return rt;
}