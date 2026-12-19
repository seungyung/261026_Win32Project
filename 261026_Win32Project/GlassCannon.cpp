#include "pch.h"
#include "GlassCannon.h"
#include "Status.h"

GlassCannon::GlassCannon()
	: StatArtifact(3, L"유리 대포", L"방어력 -30%, 공격력 +50%")
{
}

void GlassCannon::Apply(Status& stats)
{
	stats.ScaleAtk(1.5f);
	stats.ScaleDef(0.7f);
}

void GlassCannon::Remove(Status& stats)
{
	stats.ScaleAtk(1.f / 1.5f);
	stats.ScaleDef(1.f / 0.7f);
}
