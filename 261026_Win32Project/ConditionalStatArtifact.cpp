#include "pch.h"
#include "Status.h"
#include "ConditionalStatArtifact.h"

void ConditionalStatArtifact::UpdateCondition(Status& stats, const ArtifactContext& context)
{
    // 공격마다 새로 복사한 스탯에만 적용합니다.
    if (CheckCondition(context))
        Apply(stats);
}

ProGamer::ProGamer()
    : ConditionalStatArtifact(6, L"프로게이머", L"직전 패턴 노히트 시 피해 2배")
{
}

bool ProGamer::CheckCondition(const ArtifactContext& context) const
{
    return context.lastPatternNoHit;
}

void ProGamer::Apply(Status& stats)
{
    stats.damageMultiplier *= 2;
}

void ProGamer::Remove(Status& stats)
{
    stats.damageMultiplier /= 2;
}

FinalStrike::FinalStrike()
    : ConditionalStatArtifact(7, L"최후의 일격", L"적 HP 30% 이하 시 공격력 +50%")
{
}

bool FinalStrike::CheckCondition(const ArtifactContext& context) const
{
    return context.enemyMaxHp > 0.f && context.enemyHp <= context.enemyMaxHp * 0.3f;
}

void FinalStrike::Apply(Status& stats)
{
    stats.ScaleAtk(1.5f);
}

void FinalStrike::Remove(Status& stats)
{
    stats.ScaleAtk(1.f / 1.5f);
}
