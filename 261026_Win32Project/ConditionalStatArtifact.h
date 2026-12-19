#pragma once
#include "Artifact.h"

class ConditionalStatArtifact : public Artifact
{
public:
	ConditionalStatArtifact(
		int id,
		const wstring& name,
		const wstring& description) : Artifact(id, name, description)
	{
	}

	void OnAcquire(Status&) override {}
	void UpdateCondition(
		Status& stats,
		const ArtifactContext& context
	) override;

protected:
	virtual bool CheckCondition(
		const ArtifactContext& context
	) const = 0;

};

class ProGamer : public ConditionalStatArtifact
{
public:
    ProGamer();
    bool CheckCondition(const ArtifactContext& context) const override;
    void Apply(Status& stats) override;
    void Remove(Status& stats) override;
};

class FinalStrike : public ConditionalStatArtifact
{
public:
    FinalStrike();
    bool CheckCondition(const ArtifactContext& context) const override;
    void Apply(Status& stats) override;
    void Remove(Status& stats) override;
};

