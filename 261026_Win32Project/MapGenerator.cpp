#include "pch.h"
#include "MapGenerator.h"
#include "ContentLibrary.h"

Cycle MapGenerator::CreateCycle(const CycleConfig& config)
{
    ContentLibrary enemyBag(config.normalEnemy);
    ContentLibrary miniBossBag(config.miniBoss);

    Cycle cycle;
    for (StageType type : GetStageRules(config.cycle))
    {
        StageNode stage;
        stage.type = type;

        switch (stage.type) {
        case StageType::Battle:
            stage.contentId = enemyBag.Draw();
            break;
        case StageType::MiniBoss:
            stage.contentId = miniBossBag.Draw();
            break;
        case StageType::Boss:
            stage.contentId = config.boss;
            break;
        case StageType::Reward:
        case StageType::Rest:
            break;
        }

        cycle.push_back(stage);
    }

    return cycle;
}

vector<StageType> MapGenerator::GetStageRules(CycleType cycle)
{
    if (cycle == CycleType::Final)
        return CreateFinalRules();

    return CreateNormalRules();
}

vector<StageType> MapGenerator::CreateNormalRules()
{
    vector<StageType> rules =
    {
        StageType::Battle,
        StageType::Reward,
        StageType::Battle,
        StageType::MiniBoss,
        StageType::Battle,
        StageType::Reward,
        StageType::Rest,
        StageType::Boss,
    };

    return rules;
}

vector<StageType> MapGenerator::CreateFinalRules()
{
    vector<StageType> rules =
    {
        StageType::Battle,
        StageType::Reward,
        StageType::Rest,
        StageType::Boss,
    };

    return rules;
}
