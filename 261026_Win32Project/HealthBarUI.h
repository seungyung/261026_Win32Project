#pragma once
#include "Object.h"

class Character;

class HealthBarUI : public Object
{
public:
	HealthBarUI(Character* target, PenType fillPen, BrushType fillBrush)
		: m_target(target), m_fillPen(fillPen), m_fillBrush(fillBrush) {};
	void Render(HDC hdc) override;
public:
	void SetShowText(bool showText) { m_showText = showText; }
private:
	Character* m_target;
	PenType m_fillPen;
	BrushType m_fillBrush;
	bool m_showText = false;
};
