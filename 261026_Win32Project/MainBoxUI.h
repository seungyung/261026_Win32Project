#pragma once
#include <array>

#include "pch.h"
#include "Object.h"
#include "BattleSettings.h"
#include "Choice.h"

using std::array;

class MainBoxUI : public Object
{
public:
	MainBoxUI()
	{
		SetTarget(Layout::MENU_BOX_POS, Layout::MENU_BOX_SIZE);
		SnapToTarget();
	}
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void RemoveTextAll();
	void SetChoiceResult(const wstring& result) { m_choiceResult = result; }
	void SetChoiceResult(wstring&& result) { m_choiceResult = result; }
	void SetChoices(array<Choice, Layout::CHOICE_COUNT> choices)
	{
		for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
			m_choices[i] = choices[i];
	}
	void SelectFirstChoice()
	{
		m_selectChoicePointer = { 0,0 };
		m_selectChoice = 0;
	}
	void ClearSelection()
	{
		m_selectChoicePointer = { 0,0 };
		m_selectChoice = -1;
	}
	void ConfirmChoice();
public:
	bool IsSnapped();
	RECT GetInnerRect();
	void MoveChoice(Vec2 dir);
	void SetTarget(Vec2 pos, Vec2 size);
	void SnapToTarget();
private	:
	void ShowChoice(HDC hdc);
	void ShowChoiceResult(HDC hdc);
	void ShowTooltip(HDC hdc);
private:
	static constexpr int BORDER = 1;

	Vec2 m_selectChoicePointer = { 0,0 };
	int m_selectChoice = -1;
	array<Choice, Layout::CHOICE_COUNT> m_choices;
	wstring m_choiceResult;
	Vec2 m_targetPos;
	Vec2 m_targetSize;
};
