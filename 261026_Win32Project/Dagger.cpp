#include "pch.h"
#include "Dagger.h"
#include "Status.h"

Dagger::Dagger()
	: StatArtifact(2, L"단검", L"공격력 +3")
{
}

void Dagger::Apply(Status& stats)
{
	stats.atk += 3;
}

void Dagger::Remove(Status& stats)
{
	stats.atk -= 3;
}
