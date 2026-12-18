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

		for (int i = 0; i < Layout::BUTTON_COUNT; ++i)
		{
			for (int j = 0; j < Layout::CHOICE_COUNT; ++j)
			{
				//m_choices[i][j] = AddObject;
			}
		}
	}
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void RemoveTextAll();
	void SetChoiceResult(const wstring& result);
	void SetChoices(array<Choice, Layout::CHOICE_COUNT> choices)
	{
		for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
			m_choices[i] = choices[i];
	}
	bool GetIsChoosing() const { return m_isChoosing; }
	void SetIsChoosing(bool isChoosing)
	{
		if (isChoosing)
			m_selectChoice = 0;
		else
		{
			m_selectChoicePointer = { 0,0 };
			m_selectChoice = -1;
		}

		m_isChoosing = isChoosing;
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
	bool m_isChoosing = false;

	Vec2 m_selectChoicePointer = { 0,0 };
	int m_selectChoice = -1;
	array<Choice, Layout::CHOICE_COUNT> m_choices;
	wstring m_choiceResult;
	Vec2 m_targetPos;
	Vec2 m_targetSize;
};
