#include "pch.h"
#include "CreamPie.h"
#include "Player.h"

void CreamPie::Eat(Player& player)
{
	int hp = player.GetHp() + m_healAmount;
	player.SetHp(hp);
}