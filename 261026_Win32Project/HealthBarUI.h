#pragma once
#include "Object.h"

class Character;

class HealthBarUI : public Object
{
public:
	HealthBarUI(Character* target);
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetFillType(PenType pen, BrushType brush) { m_fillPen = pen; m_fillBrush = brush; }
	void SetShowText(bool showText) { m_showText = showText; }
private:
	Character* m_target;
	PenType m_fillPen = PenType::Yellow1;
	BrushType m_fillBrush = BrushType::Yellow;
	bool m_showText = false;
};
