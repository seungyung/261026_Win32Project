#pragma once
#include "Object.h"

class Player;

class HealthBarUI : public Object
{
public:
	HealthBarUI();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetPlayer(Player* player) { m_player = player; }
private:
	Player* m_player;
};

