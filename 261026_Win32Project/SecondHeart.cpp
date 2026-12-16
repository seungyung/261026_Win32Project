#include "pch.h"
#include "SecondHeart.h"
#include "CharacterStats.h"

SecondHeart::SecondHeart()
	: StatArtifact(4, L"두 번째 심장", L"최대 HP +10")
{
}

void SecondHeart::Apply(CharacterStats& stats)
{
	stats.ChangeMaxHp(10);
}

void SecondHeart::Remove(CharacterStats& stats)
{
	stats.ChangeMaxHp(-10);
}
