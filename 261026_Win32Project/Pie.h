#pragma once
#include "IEatable.h"

class Player;

class Pie : public IEatable
{
public:
	wstring GetName() override { return m_name; }
public:
	void Eat(Player& player) override;
private:
	wstring m_name = L"파이";
	wstring m_tooltip = L"HP를 5 회복 시켜줍니다.";
	int m_healAmount;
};

