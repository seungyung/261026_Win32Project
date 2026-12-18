#pragma once
#include "Enemy.h"

class Lancer : public Enemy
{
public:
	Lancer();
public:
	void Render(HDC hdc) override;
public:
	wstring_view GetName() const override { return NAME; }
private:
	static constexpr float MAX_HP = 30.f;
	static constexpr wstring_view NAME = L"창병";
};
