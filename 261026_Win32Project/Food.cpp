#include "pch.h"
#include "Food.h"
#include "Player.h"

void CinnamonPie::Eat(Player& player)
{
	float hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}

void CreamPie::Eat(Player& player)
{
	float hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}

void CherryPie::Eat(Player& player)
{
	float hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}
