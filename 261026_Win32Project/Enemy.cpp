#include "Enemy.h"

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
	m_selectedAttackIdx++;
	if (m_selectedAttackIdx >= static_cast<int>(m_attacks.size()))
			m_selectedAttackIdx = 0;
	return m_selectedAttackIdx;
}
