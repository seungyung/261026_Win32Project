#pragma once
#include <functional>

#include "Object.h"

using std::function;

class Choice
{
public:
	Choice() : m_name(L""), m_onConfirm(nullptr) {}
	Choice(const wstring& name, function<void()> onConfirm)
	{
		m_name = name;
		m_onConfirm = onConfirm;
	}
public:
	wstring GetName() const { return m_name; }
public:
	void Confirm();
private:
	wstring m_name;
	function<void()> m_onConfirm;
};

