#pragma once
#include "Object.h"
#include "functional"

using std::function;

class ButtonUI : public Object
{
public:
	void Render(HDC hdc) override;
public:
	void SetName(const wstring& name) { m_name = name; }
	void SetName(wstring&& name) { m_name = name; }

	void RegisterOnSelected(function<void()> onSelected) { OnSelected = onSelected; }
	//void RegisterOnSelected(void(*onSelected) (void)) { OnSelected = onSelected; }
public:
	void Select();
	void Deselect();
private:
	function<void()> OnSelected;
	bool m_isSelected;
	wstring m_name = L"";
};
