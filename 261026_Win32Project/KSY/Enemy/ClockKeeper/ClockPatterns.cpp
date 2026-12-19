#include "ClockPatterns.h"
#include "ClockEnemy.h"
#include "KSY/Enemy/TimeStop.h"
#include "KSY/Enemy/BossMotions.h"
#include "Player.h"

using std::move;

ClockHandsPattern::ClockHandsPattern(vector<ClockHand> hands, float spacing, Vec2 startOffset)
	: m_hands(move(hands))
	, m_spacing(spacing)
{
	m_startOffset = startOffset;
}

void ClockHandsPattern::OnStart()
{
	for (int i = 0; i < (int)m_hands.size(); ++i)
		BuildHand(m_hands[i], i == 0);
}

void ClockHandsPattern::BuildHand(const ClockHand& hand, bool withHub)
{
	if (m_spacing <= 0.f)
		return;
	Vec2 dir = Vec2::FromAngle(DegToRad(hand.startDeg));
	int count = (int)(hand.length / m_spacing);
	for (int i = withHub ? 0 : 1; i <= count; ++i)
	{
		float radius = m_spacing * i;
		if (radius >= hand.gapFrom && radius <= hand.gapTo)
			continue;
		Fire(BoxCenter() + dir * radius, {}, hand.slot);
	}
}

MidnightPattern::MidnightPattern(vector<ClockHand> hands, float spacing, Vec2 startOffset, int spearSlot, float spearInterval, float dialRadius, int spearCount)
	: ClockHandsPattern(move(hands), spacing, startOffset)
	, m_spearSlot(spearSlot)
	, m_spearInterval(spearInterval)
	, m_dialRadius(dialRadius)
	, m_spearCount(spearCount)
{
}

void MidnightPattern::OnStart()
{
	ClockHandsPattern::OnStart();
	m_timer = 0.f;
}

void MidnightPattern::OnUpdate()
{
	if (!Every(m_spearInterval, m_timer) || m_spearCount <= 0)
		return;
	int firstHour = RandomInt(0, DIAL_HOURS - 1);
	int step = DIAL_HOURS / m_spearCount;
	for (int i = 0; i < m_spearCount; ++i)
	{
		Vec2 from = DialPoint((firstHour + step * i) % DIAL_HOURS, m_dialRadius);
		Fire(from, (PlayerPos() - from).Normalized(), m_spearSlot + i);
	}
}

DialVolleyPattern::DialVolleyPattern(float interval, float dialRadius, int fanCount, float fanSpread, float speed, bool clockwise)
	: m_interval(interval)
	, m_dialRadius(dialRadius)
	, m_fanCount(fanCount)
	, m_fanSpread(fanSpread)
	, m_speed(speed)
	, m_clockwise(clockwise)
{
}

void DialVolleyPattern::OnStart()
{
	m_timer = 0.f;
	m_hour = 0;
}

int DialVolleyPattern::NextHour()
{
	if (!m_clockwise)
		return RandomInt(0, DIAL_HOURS - 1);
	int hour = m_hour;
	m_hour = (m_hour + 1) % DIAL_HOURS;
	return hour;
}

void DialVolleyPattern::OnUpdate()
{
	if (!Every(m_interval, m_timer))
		return;
	Vec2 from = DialPoint(NextHour(), m_dialRadius);
	Vec2 toPlayer = PlayerPos() - from;
	if (toPlayer.LengthSquared() <= 0.f)
		return;
	FireFan(from, toPlayer, m_fanCount, m_fanSpread, m_speed);
}

PendulumPattern::PendulumPattern(Vec2 pivot, float length, float amplitudeDeg, float period, float dropInterval, float pelletSpeed, int shotCount, float shotSpread)
	: m_pivot(pivot)
	, m_length(length)
	, m_amplitudeDeg(amplitudeDeg)
	, m_period(period)
	, m_dropInterval(dropInterval)
	, m_pelletSpeed(pelletSpeed)
	, m_shotCount(shotCount)
	, m_shotSpread(shotSpread)
{
	m_startOffset = { 0.f, -45.f };
}

void PendulumPattern::OnStart()
{
	m_swingTime = 0.f;
	m_timer = 0.f;
	m_drop = 0;
	Fire(PendulumMotion::Evaluate(m_pivot, m_length, m_amplitudeDeg, m_period, 0.f), {}, BOB_SLOT);
	if (ClockEnemy* keeper = dynamic_cast<ClockEnemy*>(m_ctx.enemy))
		keeper->ShowPendulum(m_pivot, m_length, m_amplitudeDeg, m_period);
}

void PendulumPattern::OnUpdate()
{
	if (!TimeStop::IsStopped())
		m_swingTime += fDT;
	if (!Every(m_dropInterval, m_timer))
		return;
	Vec2 bob = PendulumMotion::Evaluate(m_pivot, m_length, m_amplitudeDeg, m_period, m_swingTime);
	float side = (m_drop % 2 == 0) ? 1.f : -1.f;
	FireFan(bob, Vec2{ 0.f, side }, m_shotCount, m_shotSpread, m_pelletSpeed, PELLET_SLOT);
	++m_drop;
}

void PendulumPattern::OnEnd()
{
	if (ClockEnemy* keeper = dynamic_cast<ClockEnemy*>(m_ctx.enemy))
		keeper->HidePendulum();
}

TimeStopPattern::TimeStopPattern(float runTime, float stopTime, float volleyInterval, float dialRadius, int ringCount, float ringRadius, float ringSpeed)
	: m_runTime(runTime)
	, m_stopTime(stopTime)
	, m_volleyInterval(volleyInterval)
	, m_dialRadius(dialRadius)
	, m_ringCount(ringCount)
	, m_ringRadius(ringRadius)
	, m_ringSpeed(ringSpeed)
{
}

void TimeStopPattern::OnStart()
{
	TimeStop::Set(false);
	m_stateTime = 0.f;
	m_volleyTimer = 0.f;
	m_stopped = false;
}

void TimeStopPattern::OnUpdate()
{
	m_stateTime += fDT;
	if (m_stopped)
		UpdateStopped();
	else
		UpdateRunning();
}

void TimeStopPattern::OnEnd()
{
	TimeStop::Set(false);
	if (m_ctx.player != nullptr)
		m_ctx.player->ResetHeartKey();
}

void TimeStopPattern::UpdateRunning()
{
	if (Every(m_volleyInterval, m_volleyTimer))
	{
		Vec2 from = DialPoint(RandomInt(0, DIAL_HOURS - 1), m_dialRadius);
		Fire(from, (PlayerPos() - from).Normalized(), SPEAR_SLOT);
	}
	if (m_stateTime >= m_runTime)
		BeginStop();
}

void TimeStopPattern::UpdateStopped()
{
	if (m_stateTime >= m_stopTime)
		EndStop();
}

void TimeStopPattern::BeginStop()
{
	m_stopped = true;
	m_stateTime = 0.f;
	TimeStop::Set(true);
	if (m_ctx.player != nullptr)
		m_ctx.player->SetHeartKey(STOP_HEART_KEY);
	SpawnTrap();
}

void TimeStopPattern::EndStop()
{
	m_stopped = false;
	m_stateTime = 0.f;
	m_volleyTimer = 0.f;
	TimeStop::Set(false);
	if (m_ctx.player != nullptr)
		m_ctx.player->ResetHeartKey();
}

void TimeStopPattern::SpawnTrap()
{
	if (m_ringCount <= 0)
		return;
	Vec2 center = PlayerPos();
	float startDeg = RandomRange(0.f, 360.f / m_ringCount);
	for (int i = 0; i < m_ringCount; ++i)
	{
		Vec2 dir = Vec2::FromAngle(DegToRad(startDeg + 360.f / m_ringCount * i));
		Fire(center + dir * m_ringRadius, -dir * m_ringSpeed, PELLET_SLOT);
	}
}
