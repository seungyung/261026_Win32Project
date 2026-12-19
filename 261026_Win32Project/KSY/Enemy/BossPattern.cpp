#include "BossPattern.h"

using std::mt19937;
using std::random_device;
using std::uniform_real_distribution;
using std::uniform_int_distribution;

namespace
{
	mt19937& Engine()
	{
		static mt19937 engine{ random_device{}() };
		return engine;
	}
}

Vec2 BossPattern::RandomInBox(float margin) const
{
	RECT box = BoxRect();
	return { RandomRange(box.left + margin, box.right - margin), RandomRange(box.top + margin, box.bottom - margin) };
}

Vec2 BossPattern::RandomInBoxAwayFromPlayer(float margin, float minDistance) const
{
	Vec2 best = RandomInBox(margin);
	float bestDistance = Vec2::Distance(best, PlayerPos());
	for (int i = 1; i < MAX_SPAWN_TRY && bestDistance < minDistance; ++i)
	{
		Vec2 candidate = RandomInBox(margin);
		float distance = Vec2::Distance(candidate, PlayerPos());
		if (distance > bestDistance)
		{
			best = candidate;
			bestDistance = distance;
		}
	}
	return best;
}

float BossPattern::RandomRange(float min, float max)
{
	if (min >= max)
		return min;
	uniform_real_distribution<float> dist(min, max);
	return dist(Engine());
}

int BossPattern::RandomInt(int min, int max)
{
	if (min >= max)
		return min;
	uniform_int_distribution<int> dist(min, max);
	return dist(Engine());
}

Vec2 BossPattern::DialPoint(int hour, float radius) const
{
	return BoxCenter() + Vec2::FromAngle(DegToRad(DIAL_TOP_DEG + 360.f / DIAL_HOURS * hour)) * radius;
}
