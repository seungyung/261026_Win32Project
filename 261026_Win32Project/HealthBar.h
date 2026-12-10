#pragma once
#include "Object.h"

class Player;

class HealthBar : public Object
{
public:
	HealthBar();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetPlayer(Player* player) { m_player = player; }
private:
	Player* m_player;
};

