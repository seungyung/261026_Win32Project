#pragma once
#include "Object.h"

#include "Status.h"

using std::clamp;

class Character : public Object
{
public:
	Character(float maxHp) : m_stats(nullptr), m_hp(maxHp), m_maxHp(maxHp) {};
	virtual ~Character() = default;
public:
	//나중에 stat 시스템을 만들면 게터들 활용할 듯
	void SetHp(float hp) { m_hp = clamp(hp, 0.f, GetMaxHp()); }
	float GetHp() const { return std::min(m_hp, GetMaxHp()); }
	int GetHitCount() const { return m_hitCount; }
	void TakeDamage(float damage)
	{
		SetHp(GetHp() - damage / GetDef());
		++m_hitCount;
	}
	float GetMaxHp() const { return m_stats ? static_cast<float>(m_stats->GetMaxHp()) : m_maxHp; }
	float GetAtk() const { return m_stats ? m_stats->GetAtk() : DEFAULT_ATK; }
	float GetDef() const { return m_stats ? m_stats->GetDef() : DEFAULT_DEF; }
	bool IsDead() const { return m_hp <= 0.f; }

	void SetStats(const Status& stats)
	{
		m_stats = &stats;
		SetHp(stats.hp);
	}
protected:
	static constexpr int DEFAULT_ATK = 10;
	static constexpr int DEFAULT_DEF = 1;
private:
	const Status* m_stats;
	int m_hitCount = 0;
	float m_hp;
	float m_maxHp;
};
