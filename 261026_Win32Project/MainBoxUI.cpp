#include "MainBoxUI.h"
#include "SoundManager.h"
#include "ResourceManager.h"

using std::min;

void MainBoxUI::Update()
{
	float t = min(1.f, 10.f * fDT);
	SetPos(GetPos() + (m_targetPos - GetPos()) * t);
	SetSize(GetSize() + (m_targetSize - GetSize()) * t);
	if (IsSnapped())
		SnapToTarget();
}

void MainBoxUI::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White2);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), GetSize());

	if (IsSnapped())
	{
		ShowChoiceResult(hdc);
		ShowChoice(hdc);
		ShowTooltip(hdc);
	}
}

void MainBoxUI::RemoveTextAll()
{
	SetChoices({});
	SetChoiceResult(L"");
}

void MainBoxUI::ConfirmChoice()
{
	Choice choice = m_choices[m_selectChoice];
	if (choice.GetName().empty()) return;

	GET_SINGLE(SoundManager)->Play("UI_Confirm", 0.5f);
	choice.Confirm();
}

bool MainBoxUI::IsSnapped()
{
	return (m_targetSize - GetSize()).Length() < 1.f
		&& (m_targetPos - GetPos()).Length() < 1.f;
}

void MainBoxUI::SnapToTarget()
{
	SetPos(m_targetPos);
	SetSize(m_targetSize);
}

RECT MainBoxUI::GetInnerRect()
{
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	::InflateRect(&rt, -BORDER, -BORDER);
	return rt;
}

void MainBoxUI::ShowChoice(HDC hdc)
{
	const Vec2 topLeft = GetPos() - GetSize() / 2.f;
	const Vec2 origin = topLeft + Layout::CHOICE_ORIGIN;
	const Vec2 size = Layout::CHOICE_TEXT_SIZE;
	const Vec2 step = Layout::CHOICE_STEP;
	const UINT leftAlign = DT_LEFT | DT_VCENTER | DT_SINGLELINE;

	Texture* heart = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");

	for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
	{
		const Choice& choice = m_choices[i];
		if (choice.GetName().empty()) continue;

		int col = i % Layout::CHOICE_COL;
		int row = i / Layout::CHOICE_COL;
		Vec2 textLeft = origin + Vec2{ step.x * col, step.y * row };

		bool selected = (i == m_selectChoice);
		COLORREF color = selected ? Layout::CHOICE_COLOR_SELECT
			: Layout::CHOICE_COLOR_DEFAULT;

		if (selected)
		{
			Vec2 iconPos = { textLeft.x - Layout::CHOICE_HEART_GAP, textLeft.y };
			Utils::DrawTexture(hdc, heart, iconPos, Layout::DEFAULT_PLAYER_SIZE);
		}

		Vec2 bulletSize = { 12.f, size.y };
		Vec2 bulletPos = { textLeft.x - Layout::CHOICE_BULLET_GAP + bulletSize.x / 2.f, textLeft.y };
		Utils::DrawTextColorBox(hdc, bulletPos, bulletSize, Layout::CHOICE_BULLET, Layout::CHOICE_COLOR_DEFAULT);

		Vec2 textPos = { textLeft.x + size.x / 2.f, textLeft.y };
		Utils::DrawTextColorBox(hdc, textPos, size, choice.GetName(), color, leftAlign);
	}
}

void MainBoxUI::ShowChoiceResult(HDC hdc)
{
	if (m_choiceResult.empty()) return;

	const Vec2 topLeft = GetPos() - GetSize() / 2.f;
	const Vec2 origin = topLeft + Layout::CHOICE_ORIGIN;
	const Vec2 size = Layout::CHOICE_TEXT_SIZE;
	const UINT leftAlign = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
	const COLORREF color = Layout::CHOICERESULT_COLOR_DEFAULT;

	Vec2 bulletSize = { 12.f, size.y };
	Vec2 bulletPos = { origin.x - Layout::CHOICE_BULLET_GAP + bulletSize.x / 2.f, origin.y };
	Utils::DrawTextColorBox(hdc, bulletPos, bulletSize, Layout::CHOICE_BULLET, Layout::CHOICE_COLOR_DEFAULT);

	Vec2 textPos = { origin.x + size.x / 2.f, origin.y };
	Utils::DrawTextColorBox(hdc, textPos, size, m_choiceResult, color, leftAlign);
}

void MainBoxUI::ShowTooltip(HDC hdc)
{
	if (m_selectChoice < 0) return;

	const wstring tooltip = m_choices[m_selectChoice].GetTooltip();
	if (tooltip.empty()) return;

	Utils::DrawRect(hdc, Layout::TOOLTIP_BOX_POS, Layout::TOOLTIP_BOX_SIZE);
	Utils::DrawTextColorBox(hdc, Layout::TOOLTIP_BOX_POS, Layout::TOOLTIP_TEXT_SIZE, tooltip, Layout::TOOLTIP_COLOR, DT_LEFT | DT_TOP | DT_WORDBREAK);
}

void MainBoxUI::MoveChoice(Vec2 dir)
{
	Vec2 next = m_selectChoicePointer + dir;
	if (next.x < 0) next.x = Layout::CHOICE_COL-1;
	else if (next.x > Layout::CHOICE_COL-1) next.x = 0;
	if (next.y < 0) next.y = Layout::CHOICE_ROW-1;
	else if (next.y > Layout::CHOICE_ROW-1) next.y = 0;

	int idx = next.x + next.y * Layout::CHOICE_COL;
	if (m_choices[idx].GetName().empty())
		return;
	
	if (idx != m_selectChoice)
		GET_SINGLE(SoundManager)->Play("UI_Move");
	m_selectChoicePointer = next;
	m_selectChoice = idx;
}

void MainBoxUI::SetTarget(Vec2 pos, Vec2 size)
{
	m_targetPos = pos;
	m_targetSize = size;
}