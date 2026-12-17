#include "pch.h"
#include "CherryPie.h"
#include "Player.h"

void CherryPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}
