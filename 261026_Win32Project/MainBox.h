#pragma once
#include "pch.h"
#include "Object.h"
#include "BattleSettings.h"
#include "Choice.h"

class MainBox : public Object
{
public:
	MainBox()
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
	void SetChoice(Choice choices[Layout::CHOICE_COUNT])
	{
		for (int i = 0; i < Layout::CHOICE_COUNT; ++i)
			m_choices[i] = choices[i];
	}
public:
	bool IsSnapped();
	RECT GetInnerRect();
	void MoveChoice(Vec2 dir);
	void SetTarget(Vec2 pos, Vec2 size);
	void SnapToTarget();
private	:
	void ShowChoice(HDC hdc);
public:
	bool m_isChoosing = false;
private:
	static constexpr int BORDER = 1;

	Vec2 m_selectChoicePointer;
	int m_selectChoice = -1;
	Choice m_choices[Layout::CHOICE_COUNT];
	Vec2 m_targetPos;
	Vec2 m_targetSize;
};
