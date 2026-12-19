#include "pch.h"
#include "SecondHeart.h"
#include "Status.h"

SecondHeart::SecondHeart()
	: StatArtifact(4, L"두 번째 심장", L"최대 HP와 현재 HP +100%")
{
}

void SecondHeart::Apply(Status& stats)
{
	stats.ScaleMaxHp(2.f);
	stats.hp *= 2.f;
}

void SecondHeart::Remove(Status& stats)
{
	stats.hp *= 0.5f;
	stats.ScaleMaxHp(0.5f);
}
