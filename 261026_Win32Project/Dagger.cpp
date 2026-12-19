#include "pch.h"
#include "Dagger.h"
#include "Status.h"

Dagger::Dagger()
	: StatArtifact(2, L"단검", L"공격력 +20%")
{
}

void Dagger::Apply(Status& stats)
{
	stats.ScaleAtk(1.2f);
}

void Dagger::Remove(Status& stats)
{
	stats.ScaleAtk(1.f / 1.2f);
}
