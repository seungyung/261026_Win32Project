#include "pch.h"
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
	if (!Every(m_interval, m_timer))
		return;
	Vec2 from = EnemyPos();
	FireFan(from, PlayerPos() - from, m_count, m_spreadDeg, m_speed);
}
