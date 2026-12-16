#pragma once

class Player;

class IEatable
{
public:
	virtual ~IEatable() = default;
public:
	virtual wstring GetName() const = 0;
public:
	virtual void Eat(Player& player) = 0;
};

