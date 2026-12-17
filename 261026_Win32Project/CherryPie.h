#pragma once
#include "IEatable.h"

class Player;

class CherryPie : public IEatable
{
public:
	const wstring& GetName() const override { return m_name; }
	const wstring& GetTooltip() const override { return m_tooltip; }
	int GetHealAmount() const override { return m_healAmount; }
public:
	void Eat(Player& player) override;
private:
	wstring m_name = L"체리 파이";
	wstring m_tooltip = L"HP를 9 회복 시켜줍니다.";
	int m_healAmount = 5;
};

