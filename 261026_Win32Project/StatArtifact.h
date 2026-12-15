#pragma once
#include "Artifact.h"
class StatArtifact : public Artifact
{
public:
    StatArtifact(int id, const wstring& name, const wstring& description)
    : Artifact(id, name, description) 
    {
    }
    
    void UpdateCondition(
        CharacterStats& stats,
        const ArtifactContext& context
    ) override;
};

