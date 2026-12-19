#pragma once
#include "BulletPattern.h"

class BossPattern : public BulletPattern
{
public:
	Vec2 GetPlayerStartPos() const override { return Layout::DEFEND_BOX_POS + m_startOffset; }
protected:
	Vec2 RandomInBox(float margin) const;
	Vec2 RandomInBoxAwayFromPlayer(float margin, float minDistance) const;
	Vec2 DialPoint(int hour, float radius) const;
	static float RandomRange(float min, float max);
	static int RandomInt(int min, int max);
protected:
	static constexpr int MAX_SPAWN_TRY = 8;
	static constexpr int DIAL_HOURS = 12;
	static constexpr float DIAL_TOP_DEG = -90.f;
	Vec2 m_startOffset;
};
