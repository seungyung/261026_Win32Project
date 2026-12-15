#pragma once
#include "Object.h"

struct CharacterStats
{
	int hp = 20;
	int maxHp = 20;
	int atk = 10;
	float def = 1.f;

	void ChangeMaxHp(int amount, int percent = 0)
	{
		const int previous = maxHp;
		m_baseMaxHp += amount;
		m_hpPercent += percent;
		maxHp = std::max(1, (m_baseMaxHp * m_hpPercent + 50) / 100);
		if (hp > 0)
			hp = std::clamp(hp + maxHp - previous, 1, maxHp);
	}

private:
	int m_baseMaxHp = 20;
	int m_hpPercent = 100;
};

class Character : public Object
{
public:
	virtual ~Character() = default;

	int GetHp() const { return m_stats.hp; }
	int GetMaxHp() const { return m_stats.maxHp; }
	int GetAtk() const { return m_stats.atk; }
	float GetDef() const { return m_stats.def; }
	bool IsDead() const { return m_stats.hp <= 0; }

	void TakeDamage(int damage)
	{
		if (damage > 0)
			m_stats.hp = std::max(0, m_stats.hp - damage);
	}

	void SetStats(const CharacterStats& stats) { m_stats = stats; }

private:
	CharacterStats m_stats;
};
