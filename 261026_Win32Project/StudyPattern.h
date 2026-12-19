#pragma once
#include "BulletPattern.h"

class StudyPattern : public BulletPattern
{
public:
	StudyPattern(int count, float spreadDeg, float speed, float interval);
protected:
	void OnStart() override;
	void OnUpdate() override;
};

