#include "LancerPatterns.h"

void HeartModePattern::OnStart()
{
	ApplyHeart(m_heartMode);
	OnBegin();
}

void HeartModePattern::OnEnd()
{
	ApplyHeart(HeartMode::Normal);
}

void HeartModePattern::ApplyHeart(HeartMode mode)
{
	if (m_ctx.player != nullptr)
		m_ctx.player->SetHeartMode(mode);
}

SpearWallPattern::SpearWallPattern(HeartMode heartMode, float interval, int spearCount, int gapSize, bool alternateSides)
	: HeartModePattern(heartMode)
	, m_interval(interval)
	, m_spearCount(spearCount)
	, m_gapSize(gapSize)
	, m_alternateSides(alternateSides)
{
}

void SpearWallPattern::OnBegin()
{
	m_timer = m_interval * 0.5f;
	m_wave = 0;
}

void SpearWallPattern::OnUpdate()
{
	if (!Every(m_interval, m_timer))
		return;
	FireWall(m_alternateSides && m_wave % 2 == 1);
	++m_wave;
}

void SpearWallPattern::FireWall(bool fromLeft)
{
	if (m_spearCount <= m_gapSize || m_spearCount < 2)
		return;
	RECT box = BoxRect();
	int gapStart = RandomInt(0, m_spearCount - m_gapSize);
	for (int i = 0; i < m_spearCount; ++i)
	{
		if (i >= gapStart && i < gapStart + m_gapSize)
			continue;
		float t = (i + 0.5f) / m_spearCount;
		Vec2 pos = fromLeft
			? Vec2{ box.left + EDGE, box.top + (box.bottom - box.top) * t }
			: Vec2{ box.left + (box.right - box.left) * t, box.top + EDGE };
		if (Vec2::Distance(pos, PlayerPos()) < SAFE_DISTANCE)
			continue;
		Fire(pos, fromLeft ? Vec2{ 1.f, 0.f } : Vec2{ 0.f, 1.f });
	}
}

LanceThrustPattern::LanceThrustPattern(HeartMode heartMode, float interval, int spearCount, float outset)
	: HeartModePattern(heartMode)
	, m_interval(interval)
	, m_spearCount(spearCount)
	, m_outset(outset)
{
}

void LanceThrustPattern::OnBegin()
{
	m_timer = 0.f;
}

void LanceThrustPattern::OnUpdate()
{
	if (!Every(m_interval, m_timer))
		return;
	for (int i = 0; i < m_spearCount; ++i)
	{
		Vec2 from = RandomEdgePoint();
		Vec2 toPlayer = PlayerPos() - from;
		if (toPlayer.LengthSquared() > 0.f)
			Fire(from, toPlayer.Normalized());
	}
}

Vec2 LanceThrustPattern::RandomEdgePoint() const
{
	RECT box = BoxRect();
	float left = box.left - m_outset;
	float right = box.right + m_outset;
	float top = box.top - m_outset;
	float bottom = box.bottom + m_outset;
	switch (RandomInt(0, 3))
	{
	case 0: return { RandomRange(left, right), top };
	case 1: return { RandomRange(left, right), bottom };
	case 2: return { left, RandomRange(top, bottom) };
	default: return { right, RandomRange(top, bottom) };
	}
}
