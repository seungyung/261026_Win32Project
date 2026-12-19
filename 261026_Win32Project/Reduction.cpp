#include "pch.h"
#include "Reduction.h"
#include "Status.h"

Reduction::Reduction()
	: StatArtifact(1, L"축소", L"최대 HP -10%, 방어력 +20%")
{
}

void Reduction::Apply(Status& stats)
{
	stats.ScaleMaxHp(0.9);
	stats.ScaleDef(1.2f);
}

void Reduction::Remove(Status& stats)
{
	stats.ScaleMaxHp(1.f / 0.9);
	stats.ScaleDef(1.f / 1.2f);
}
