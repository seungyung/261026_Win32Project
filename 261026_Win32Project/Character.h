#pragma once
#include "Object.h"

class CharacterStats;

using std::clamp;

class Character : public Object
{
public:
	Character()
	{
		m_hp = 20;
	}
	virtual ~Character() = default;
public:
	//나중에 stat 시스템을 만들면 게터들 활용할 듯
	void SetHp(int hp) { m_hp = clamp(hp, 0, DEFAULT_MAXHP); }
	int GetHp() const { return m_hp; }
	int GetMaxHp() const { return DEFAULT_MAXHP; }
	int GetAtk() const { return DEFAULT_ATK; }
	int GetDef() const { return DEFAULT_DEF; }
	bool IsDead() const { return m_hp <= 0; }

	void SetStats(CharacterStats& stats) { m_stats = &stats; }
protected:
	static constexpr int DEFAULT_ATK = 10;
	static constexpr int DEFAULT_MAXHP = 20;
	static constexpr int DEFAULT_DEF = 1;
private:
	CharacterStats* m_stats;
	int m_hp = 20;
};
