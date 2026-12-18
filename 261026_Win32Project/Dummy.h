#pragma once
#include "Enemy.h"

class Dummy : public Enemy
{
public:
	Dummy() : Enemy(MAX_HP) {}
public:
	void Render(HDC hdc) override;
public:
	wstring GetName() const override { return m_name; } ;
private: 
	static constexpr float MAX_HP = 20.f;
	wstring m_name = L"´õ¹Ì º¿";
};

