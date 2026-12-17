#pragma once
#include "Object.h"

class Status;

using std::clamp;

class Character : public Object
{
public:
	Character(float maxHp) : m_stats(nullptr), m_hp(maxHp), m_maxHp(maxHp) {};
	virtual ~Character() = default;
public:
	//나중에 stat 시스템을 만들면 게터들 활용할 듯
	void SetHp(float hp) { m_hp = clamp(hp, 0.f, m_maxHp); }
	float GetHp() const { return m_hp; }
	void TakeDamage(float damage) { SetHp(m_hp - damage); }
	float GetMaxHp() const { return m_maxHp; }
	int GetAtk() const { return DEFAULT_ATK; }
	int GetDef() const { return DEFAULT_DEF; }
	bool IsDead() const { return m_hp <= 0.f; }

	void SetStats(Status& stats) { m_stats = &stats; }
protected:
	static constexpr int DEFAULT_ATK = 10;
	static constexpr int DEFAULT_DEF = 1;
private:
	Status* m_stats;
	float m_hp;
	float m_maxHp;
};
