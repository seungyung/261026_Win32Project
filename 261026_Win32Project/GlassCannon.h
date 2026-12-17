#pragma once
#include "StatArtifact.h"

class GlassCannon : public StatArtifact
{
public:

	GlassCannon();

	// StatArtifact을(를) 통해 상속됨
	void Apply(Status& stats) override;
	void Remove(Status& stats) override;
};

