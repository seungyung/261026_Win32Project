#pragma once
#include "Object.h"
#include "functional"

using function = std::function<void()>;

class Button : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetName(wstring name) { m_name = name; }

	void RegisterOnSelected(function onSelected) { OnSelected = onSelected; }
	//void RegisterOnSelected(void(*onSelected) (void)) { OnSelected = onSelected; }
public:
	void Select();
	void Deselect();
private:
	function OnSelected;
	bool m_isSelected;
	wstring m_name = L"";
};
