#include "pch.h"
#include "GlassCannon.h"
#include "CharacterStats.h"

GlassCannon::GlassCannon()
	: StatArtifact(3, L"유리 대포", L"공격력 +6, 최대 HP -5")
{
}

void GlassCannon::Apply(CharacterStats& stats)
{
	stats.atk += 6;
	stats.ChangeMaxHp(-5);
}

void GlassCannon::Remove(CharacterStats& stats)
{
	stats.atk -= 6;
	stats.ChangeMaxHp(5);
}
