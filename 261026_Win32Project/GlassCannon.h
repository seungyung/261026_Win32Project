#pragma once
#include "StatArtifact.h"

class GlassCannon : public StatArtifact
{
public:

	GlassCannon();

	// StatArtifact을(를) 통해 상속됨
	void Apply(CharacterStats& stats) override;
	void Remove(CharacterStats& stats) override;
};

