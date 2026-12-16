#pragma once
#include "IEatable.h"

class Player;

class CinnamonPie : public IEatable
{
public:
	wstring GetName() const override { return m_name; }
public:
	void Eat(Player& player) override;
private:
	wstring m_name = L"시나몬 파이";
	wstring m_tooltip = L"HP를 5 회복 시켜줍니다.";
	int m_healAmount;
};

