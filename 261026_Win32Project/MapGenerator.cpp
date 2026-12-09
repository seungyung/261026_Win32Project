#include "pch.h"
#include "MapGenerator.h"
#include "ContentLibrary.h"

Cycle MapGenerator::CreateCycle(const CycleConfig& config)
{
    ContentLibrary enemyBag(config.normalEnemy);
    ContentLibrary miniBossBag(config.miniBoss);
    ContentLibrary eventBag(config.events);

    Cycle cycle;
    for (const StageRule& rule : GetStageRules(config.cycle))
    {
        StageNode stage;
        stage.type = PickStageType(rule);

        switch (stage.type) {
        case StageType::Battle:
            stage.contentId = enemyBag.Draw();
            break;
        case StageType::MiniBoss:
            stage.contentId = miniBossBag.Draw();
            break;
        case StageType::Event:
            stage.contentId = eventBag.Draw();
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

vector<StageRule> MapGenerator::GetStageRules(CycleType cycle)
{
    if (cycle == CycleType::Final)
        return CreateFinalRules();

    return CreateNormalRules();
}

vector<StageRule> MapGenerator::CreateNormalRules()
{
    vector<StageRule> rules =
    {
        { { StageType::Battle } },
        { { StageType::Reward, StageType::Event } },
        { { StageType::Battle, StageType::Reward, StageType::Event } },
        { { StageType::MiniBoss } },
        { { StageType::Battle } },
        { { StageType::Reward, StageType::Event } },
        { { StageType::Rest } },
        { { StageType::Boss } },
    };

    return rules;
}

vector<StageRule> MapGenerator::CreateFinalRules()
{
    vector<StageRule> rules =
    {
        { { StageType::Battle } },
        { { StageType::Reward, StageType::Event } },
        { { StageType::Rest } },
        { { StageType::Boss } },
    };

    return rules;
}

StageType MapGenerator::PickStageType(const StageRule& rule)
{
    int index = rand() % static_cast<int>(rule.candidates.size());
    return rule.candidates[index];
}
