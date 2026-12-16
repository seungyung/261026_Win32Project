#include "pch.h"
#include "Pie.h"
#include "Player.h"

void Pie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}
