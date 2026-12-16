#include "MainBox.h"
#include "ResourceManager.h"

void MainBox::Update()
{
	float t = std::min(1.f, 10.f * fDT);
	SetPos(GetPos() + (m_targetPos - GetPos()) * t);
	SetSize(GetSize() + (m_targetSize - GetSize()) * t);
	if (IsSnapped())
		SnapToTarget();
}
void MainBox::Render(HDC hdc)
{
	{
		GDISelector pen(hdc, PenType::White2);
		GDISelector brush(hdc, BrushType::Hollow);
		Utils::DrawRect(hdc, GetPos(), GetSize());
	}

	if (!IsSnapped())
		ShowChoice(hdc);
}
bool MainBox::IsSnapped()
{
	return (m_targetSize - GetSize()).Length() < 1.f
		&& (m_targetPos - GetPos()).Length() < 1.f;
}
void MainBox::SnapToTarget()
{
	SetPos(m_targetPos);
	SetSize(m_targetSize);
}
RECT MainBox::GetInnerRect()
{
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	::InflateRect(&rt, -BORDER, -BORDER);
	return rt;
}
void MainBox::ShowChoice(HDC hdc)
{
	Vec2 topLeft = GetPos() - GetSize() / 2.f;
	Vec2 offset = { -20.f, 40.f };
	Vec2 size = Layout::CHOICE_TEXT_SIZE;
	Vec2 half = { size.x / 2, 0 };
	Vec2 pos = topLeft + offset + half;
	COLORREF color = Layout::CHOICE_COLOR_DEFAULT;
	for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
	{
		Choice choice = m_choices[i];
		if (i == m_selectChoice)
		{
			color = Layout::CHOICE_COLOR_SELECT;
			Vec2 iconPos = Vec2(pos.x - 10.f, pos.y);
			pos.x += 10.f;

			GDISelector pen(hdc, PenType::Red);
			GDISelector brush(hdc, BrushType::Red);
			Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");
			Utils::DrawTexture(hdc, tex, iconPos, Layout::DEFAULT_PLAYER_SIZE);
		}

		Utils::DrawTextColorBox(hdc, pos, size, choice.GetName(), color);
	}
}
void MainBox::MoveChoice(Vec2 dir)
{
	Vec2 next = m_selectChoicePointer + dir;
	if (next.x < 0) next.x = Layout::CHOICE_ROW;
	else if (next.x > Layout::CHOICE_ROW) next.x = 0;
	if (next.y < 0) next.y = Layout::CHOICE_COL;
	else if (next.y > Layout::CHOICE_COL) next.y = 0;

	int idx = next.x + next.y * Layout::CHOICE_COL;
	m_selectChoice = idx;
}
void MainBox::SetTarget(Vec2 pos, Vec2 size)
{
	m_targetPos = pos;
	m_targetSize = size;
}