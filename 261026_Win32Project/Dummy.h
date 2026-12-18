#pragma once
#include "Enemy.h"

class Dummy : public Enemy
{
public:
	Dummy() : Enemy(MAX_HP) {}
public:
	void Render(HDC hdc) override;
public:
	wstring_view GetName() const override { return NAME; } ;
private: 
	static constexpr float MAX_HP = 20.f;
	static constexpr wstring_view NAME = L"´õ¹Ì º¿";
};

