#include "pch.h"
#include "Redution.h"
#include "Character.h"

Redution::Redution()
	: StatArtifact(1, L"축소", L"최대 HP -10%, 방어력 +20%")
{
}

void Redution::Apply(CharacterStats& stats)
{
	stats.ChangeMaxHp(0, -10);
	stats.def *= 1.2f;
}

void Redution::Remove(CharacterStats& stats)
{
	stats.ChangeMaxHp(0, 10);
	stats.def /= 1.2f;
}
