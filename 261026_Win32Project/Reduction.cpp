#include "pch.h"
#include "Reduction.h"
#include "CharacterStats.h"

Reduction::Reduction()
	: StatArtifact(1, L"축소", L"최대 HP -10%, 방어력 +20%")
{
}

void Reduction::Apply(CharacterStats& stats)
{
	stats.ChangeMaxHp(0, -10);
	stats.def *= 1.2f;
}

void Reduction::Remove(CharacterStats& stats)
{
	stats.ChangeMaxHp(0, 10);
	stats.def /= 1.2f;
}
