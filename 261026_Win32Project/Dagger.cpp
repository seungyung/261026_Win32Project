#include "pch.h"
#include "Dagger.h"
#include "CharacterStats.h"

Dagger::Dagger()
	: StatArtifact(2, L"단검", L"공격력 +3")
{
}

void Dagger::Apply(CharacterStats& stats)
{
	stats.atk += 3;
}

void Dagger::Remove(CharacterStats& stats)
{
	stats.atk -= 3;
}
