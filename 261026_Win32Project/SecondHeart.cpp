#include "pch.h"
#include "SecondHeart.h"
#include "Status.h"

SecondHeart::SecondHeart()
	: StatArtifact(4, L"두 번째 심장", L"최대 HP +10")
{
}

void SecondHeart::Apply(Status& stats)
{
	stats.ChangeMaxHp(10);
}

void SecondHeart::Remove(Status& stats)
{
	stats.ChangeMaxHp(-10);
}
