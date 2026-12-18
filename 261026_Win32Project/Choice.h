#pragma once
#include <functional>

#include "Object.h"

using std::function;

class Choice
{
public:
	Choice() : m_name(L""), m_onConfirm(nullptr) {}
	Choice(const wstring& name, function<void()> onConfirm, const wstring& tooltip = L"")
	{
		m_name = name;
		m_onConfirm = onConfirm;
		m_tooltip = tooltip;
	}
	Choice(wstring&& name, function<void()> onConfirm, wstring&& tooltip = L"")
	{
		m_name = name;
		m_onConfirm = onConfirm;
		m_tooltip = tooltip;
	}
public:
	wstring GetName() const { return m_name; }
	wstring GetTooltip() const { return m_tooltip; }
public:
	void Confirm();
private:
	wstring m_name;
	wstring m_tooltip;
	function<void()> m_onConfirm;
};

