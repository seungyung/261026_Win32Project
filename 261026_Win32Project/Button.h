#pragma once
#include "Object.h"

class Button : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetSelected(bool isSelected) { m_isSelected = isSelected; }
private:
	bool m_isSelected;
	wstring m_name;
};
