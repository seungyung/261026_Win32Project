#include "Enemy.h"

using std::max;
using std::sin;
using std::cos;

void Enemy::Update()
{
	m_time += fDT;
	m_phaseChangeTime = max(0.f, m_phaseChangeTime - fDT);
	if (IsDead())
		m_deathTime += fDT;
	CheckPhaseTwo();
}

BulletAttack* Enemy::NextAttack()
{
	if (m_attacks.empty())
		return nullptr;
	int idx = NextIndex();
	++m_turn;
	return m_attacks[idx].get();
}
int Enemy::NextIndex()
{
	m_selectedAttackIdx++;
	if (m_selectedAttackIdx >= static_cast<int>(m_attacks.size()))
			m_selectedAttackIdx = 0;
	return m_selectedAttackIdx;
}

void Enemy::CheckPhaseTwo()
{
	if (m_phase != EnemyPhase::One || m_phaseTwoHp <= 0.f || IsDead() || GetHp() > m_phaseTwoHp)
		return;
	EnterPhaseTwo();
}

void Enemy::EnterPhaseTwo()
{
	m_phase = EnemyPhase::Two;
	m_phaseChangeTime = PHASE_CHANGE_TIME;
	for (auto& attack : m_attacks)
		m_retiredAttacks.push_back(move(attack));
	m_attacks.clear();
	m_selectedAttackIdx = -1;
	BuildPhaseTwo();
}

Vec2 Enemy::GetShakeOffset() const
{
	float power = 0.f;
	if (IsDead())
		power = SHAKE_POWER * max(0.f, 1.f - m_deathTime / DEATH_TIME);
	else if (IsPhaseChanging())
		power = SHAKE_POWER * (m_phaseChangeTime / PHASE_CHANGE_TIME);
	if (power <= 0.f)
		return {};
	return { sin(m_time * 71.f) * power, cos(m_time * 53.f) * power };
}

bool Enemy::IsHiddenByDeath() const
{
	if (!IsDead())
		return false;
	return m_deathTime >= DEATH_TIME || (int)(m_deathTime / BLINK_INTERVAL) % 2 == 1;
}

void Enemy::DrawPhaseFlash(HDC hdc, Vec2 center) const
{
	if (!IsPhaseChanging() || (int)(m_phaseChangeTime / BLINK_INTERVAL) % 2 == 1)
		return;
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, center, GetSize() + FLASH_PADDING);
}
