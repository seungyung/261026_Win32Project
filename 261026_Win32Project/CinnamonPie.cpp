#include "pch.h"
#include "CinnamonPie.h"
#include "Player.h"

void CinnamonPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}
