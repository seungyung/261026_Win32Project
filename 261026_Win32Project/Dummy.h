#pragma once
#include "Enemy.h"

class Dummy : public Enemy
{
public:
	void Render(HDC hdc) override;
public:
	wstring GetName() const override { return m_name; } ;
private:
	wstring m_name = L"´õ¹Ì º¿";
};

