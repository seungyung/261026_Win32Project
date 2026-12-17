#include "pch.h"
#include "Food.h"
#include "Player.h"

void CinnamonPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}

void CreamPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}

void CherryPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}
