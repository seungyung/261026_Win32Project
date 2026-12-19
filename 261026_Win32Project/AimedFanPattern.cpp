#include "pch.h"
#include "SoundManager.h"
#include "AimedFanPattern.h"

AimedFanPattern::AimedFanPattern(int count, float spreadDeg, float speed, float interval)
	: m_count(count)
	, m_spreadDeg(spreadDeg)
	, m_speed(speed)
	, m_interval(interval)
{
}

void AimedFanPattern::OnStart()
{
	m_timer = 0.f;
}

void AimedFanPattern::OnUpdate()
{
	constexpr float warningTime = 0.25f;
	float warningAt = m_interval - warningTime;
	if (m_timer < warningAt && m_timer + fDT >= warningAt && Elapsed() + warningTime <= GetDuration())
		GET_SINGLE(SoundManager)->Play("Enemy_Warning", 0.35f);
	if (!Every(m_interval, m_timer))
		return;
	Vec2 from = EnemyPos();
	FireFan(from, PlayerPos() - from, m_count, m_spreadDeg, m_speed);
	GET_SINGLE(SoundManager)->Play("Enemy_Shoot", 0.45f);
}
