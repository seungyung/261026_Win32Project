#pragma once

class Player;

class IEatable
{
public:
	virtual ~IEatable() = default;
public:
	virtual const wstring& GetName() const = 0;
	virtual const wstring& GetTooltip() const = 0;
	virtual int GetHealAmount() const = 0;
public:
	virtual void Eat(Player& player) = 0;
};

