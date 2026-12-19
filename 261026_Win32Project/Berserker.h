#pragma once
#include "ConditionalStatArtifact.h"

class Berserker : public ConditionalStatArtifact
{
public:
    Berserker();
    bool CheckCondition(const ArtifactContext& context) const override;
    void Apply(Status& stats) override;
    void Remove(Status& stats) override;
};
