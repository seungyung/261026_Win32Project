#pragma once
#include "StatArtifact.h"

class Reduction : public StatArtifact
{
	
public:

	Reduction();

	// StatArtifact을(를) 통해 상속됨
	void Apply(CharacterStats& stats) override;
	void Remove(CharacterStats& stats) override;
};

