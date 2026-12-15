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

	void UpdateCondition(
		CharacterStats& stats,
		const ArtifactContext& context
	) override;

protected:
	virtual bool CheckCondition(
		const ArtifactContext& context
	) const = 0;

private:
	bool m_isActive = false;
};

