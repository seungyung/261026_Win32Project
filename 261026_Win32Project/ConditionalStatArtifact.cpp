#include "pch.h"
#include "ConditionalStatArtifact.h"

void ConditionalStatArtifact::UpdateCondition(CharacterStats& stats, const ArtifactContext& context)
{
    bool shouldActivate = CheckCondition(context);

    if (shouldActivate == m_isActive)
        return;

    m_isActive = shouldActivate;

    if (m_isActive)
    {
        Apply(stats);
    }
    else
    {
        Remove(stats);
    }
}
