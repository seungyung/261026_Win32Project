#include "pch.h"
#include "Berserker.h"
#include "Status.h"

Berserker::Berserker()
    : ConditionalStatArtifact(5, L"버서커", L"HP 50% 미만 시 공격력 2배")
{
}

bool Berserker::CheckCondition(const ArtifactContext& context) const
{
    return context.currentHp < context.maxHp * 0.5f;
}

void Berserker::Apply(Status& stats)
{
    stats.ScaleAtk(2.f);
}

void Berserker::Remove(Status& stats)
{
    stats.ScaleAtk(1.f / 2.f);
}
