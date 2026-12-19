#include "ClockEnemy.h"
#include "ClockPatterns.h"
#include "KSY/Enemy/BossBullets.h"
#include "KSY/Enemy/BossMotions.h"
#include "KSY/Enemy/TimeStop.h"
#include "ResourceManager.h"

using std::vector;
using std::wstring;

ClockEnemy::ClockEnemy() : Enemy(MAX_HP)
{
	ResourceManager* resources = GET_SINGLE(ResourceManager);
	m_texture = resources->GetTexture(wstring(TEXTURE_KEY));
	m_frozenTexture = resources->GetTexture(wstring(FROZEN_TEXTURE_KEY));
	m_madTexture = resources->GetTexture(wstring(MAD_TEXTURE_KEY));
	m_madFrozenTexture = resources->GetTexture(wstring(MAD_FROZEN_TEXTURE_KEY));
	BuildPhaseOne();
	SetPhaseTwo(PHASE_TWO_RATIO);
}

ClockEnemy::~ClockEnemy()
{
	TimeStop::Set(false);
}

void ClockEnemy::BuildPhaseOne()
{
	AddAttack<ClockHandsPattern>({ BossBullets::HandPellet(HANDS_SPEED) },
		vector<ClockHand>{
			{ 0, HAND_LENGTH, -90.f, 50.f, 72.f },
			{ 0, HAND_LENGTH, 90.f, 18.f, 40.f } },
		HAND_SPACING, HANDS_START)
		.BoxSize(HANDS_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(HANDS_TIME);
	AddAttack<DialVolleyPattern>({ BossBullets::DialSpear(DIAL_DELAY, DIAL_SPEED) }, DIAL_INTERVAL, DIAL_RADIUS, 1, 0.f, 1.f, true)
		.BoxSize(DIAL_BOX)
		.Duration(DIAL_TIME);
	AddAttack<PendulumPattern>({ BossBullets::Bob(Layout::DEFAULT_ENEMY_POS, PENDULUM_LENGTH, PENDULUM_AMPLITUDE, PENDULUM_PERIOD), BossBullets::Pellet() },
		Layout::DEFAULT_ENEMY_POS, PENDULUM_LENGTH, PENDULUM_AMPLITUDE, PENDULUM_PERIOD, PENDULUM_DROP_INTERVAL, PENDULUM_PELLET_SPEED, PENDULUM_SHOT_COUNT, PENDULUM_SHOT_SPREAD)
		.BoxSize(PENDULUM_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(PENDULUM_TIME);
}

void ClockEnemy::BuildPhaseTwo()
{
	AddAttack<TimeStopPattern>({ BossBullets::DialSpear(STOP_DELAY, STOP_SPEED), BossBullets::FrozenPellet() },
		STOP_RUN, STOP_FREEZE, STOP_VOLLEY, DIAL_RADIUS, STOP_RING, STOP_RING_RADIUS, STOP_RING_SPEED)
		.BoxSize(STOP_BOX)
		.Duration(STOP_TIME);
	AddAttack<DialVolleyPattern>({ BossBullets::RewindStar(REWIND_DELAY, REWIND_BRAKE, wstring(REWIND_TEXTURE_KEY)) },
		REWIND_INTERVAL, DIAL_RADIUS, REWIND_FAN, REWIND_SPREAD, REWIND_SPEED, false)
		.BoxSize(REWIND_BOX)
		.Duration(REWIND_TIME);
	AddAttack<MidnightPattern>({ BossBullets::HandPellet(MIDNIGHT_HAND_SPEED), BossBullets::DialSpear(MIDNIGHT_SPEAR_DELAY, MIDNIGHT_SPEAR_SPEED),
		BossBullets::DialSpear(MIDNIGHT_SPEAR_DELAY, MIDNIGHT_SLOW_SPEAR_SPEED, wstring(SLOW_SPEAR_TEXTURE_KEY)) },
		vector<ClockHand>{
			{ 0, HAND_LENGTH, -90.f, 52.f, 74.f },
			{ 0, HAND_LENGTH, 30.f, 18.f, 40.f },
			{ 0, HAND_LENGTH, 150.f, 34.f, 56.f } },
		HAND_SPACING, MIDNIGHT_START, 1, MIDNIGHT_SPEAR_INTERVAL, DIAL_RADIUS, MIDNIGHT_SPEAR_COUNT)
		.BoxSize(MIDNIGHT_BOX)
		.Clip(BulletClip::InsideBox)
		.Duration(MIDNIGHT_TIME);
}

wstring_view ClockEnemy::GetName() const
{
	return GetPhase() == EnemyPhase::One ? NAME : MAD_NAME;
}

void ClockEnemy::Update()
{
	Enemy::Update();
	if (m_pendulumOn && !TimeStop::IsStopped())
		m_pendulumTime += fDT;
}

void ClockEnemy::ShowPendulum(Vec2 pivot, float length, float amplitudeDeg, float period)
{
	m_pendulumOn = true;
	m_pendulumPivot = pivot;
	m_pendulumLength = length;
	m_pendulumAmplitude = amplitudeDeg;
	m_pendulumPeriod = period;
	m_pendulumTime = 0.f;
}

Texture* ClockEnemy::CurrentTexture() const
{
	bool frozen = TimeStop::IsStopped();
	if (GetPhase() == EnemyPhase::Two)
		return frozen ? m_madFrozenTexture : m_madTexture;
	return frozen ? m_frozenTexture : m_texture;
}

void ClockEnemy::Render(HDC hdc)
{
	if (IsHiddenByDeath())
		return;
	Vec2 center = GetPos() + GetShakeOffset();
	DrawPendulum(hdc, center);
	Utils::DrawTexture(hdc, CurrentTexture(), center, GetSize());
	DrawPhaseFlash(hdc, center);
}

void ClockEnemy::DrawPendulum(HDC hdc, Vec2 center) const
{
	if (!m_pendulumOn)
		return;
	Vec2 bob = PendulumMotion::Evaluate(m_pendulumPivot, m_pendulumLength, m_pendulumAmplitude, m_pendulumPeriod, m_pendulumTime);
	Vec2 dir = (bob - m_pendulumPivot).Normalized();
	GDISelector pen(hdc, PenType::Gray);
	Utils::DrawLine(hdc, center + dir * ROPE_START, bob);
}
