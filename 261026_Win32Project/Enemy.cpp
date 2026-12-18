#include "pch.h"
#include <numeric>
#include "Enemy.h"

using std::iota;
using std::shuffle;
using std::mt19937;
using std::random_device;

Attack* Enemy::NextAttack()
{
	if (m_attacks.empty())
		return nullptr;
	int idx = SelectAttackIndex();
	++m_turn;
	return m_attacks[idx].get();
}

int Enemy::SelectAttackIndex()
{
	if (m_attackBag.empty())
	{
		static mt19937 rng(random_device{}());
		m_attackBag.resize(m_attacks.size());
		iota(m_attackBag.begin(), m_attackBag.end(), 0);
		shuffle(m_attackBag.begin(), m_attackBag.end(), rng);
	}
	int idx = m_attackBag.back();
	m_attackBag.pop_back();
	return idx;
}
