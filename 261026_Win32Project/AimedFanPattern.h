#pragma once
#include "BulletPattern.h"

class AimedFanPattern : public BulletPattern
{
public:
	AimedFanPattern(int count, float spreadDeg, float speed, float interval);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	int m_count;
	float m_spreadDeg;
	float m_speed;
	float m_interval;
	float m_timer = 0.f;
};
