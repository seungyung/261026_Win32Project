#pragma once
#include "KSY/Enemy/BossPattern.h"

using std::vector;
using std::wstring_view;

struct ClockHand
{
	int slot = 0;
	float length = 0.f;
	float startDeg = 0.f;
	float gapFrom = 0.f;
	float gapTo = 0.f;
};

class ClockHandsPattern : public BossPattern
{
public:
	ClockHandsPattern(vector<ClockHand> hands, float spacing, Vec2 startOffset);
protected:
	void OnStart() override;
	void OnUpdate() override {}
private:
	void BuildHand(const ClockHand& hand, bool withHub);
private:
	vector<ClockHand> m_hands;
	float m_spacing;
};

class MidnightPattern : public ClockHandsPattern
{
public:
	MidnightPattern(vector<ClockHand> hands, float spacing, Vec2 startOffset, int spearSlot, float spearInterval, float dialRadius, int spearCount);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	int m_spearSlot;
	float m_spearInterval;
	float m_dialRadius;
	int m_spearCount;
	float m_timer = 0.f;
};

class DialVolleyPattern : public BossPattern
{
public:
	DialVolleyPattern(float interval, float dialRadius, int fanCount, float fanSpread, float speed, bool clockwise);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	int NextHour();
private:
	float m_interval;
	float m_dialRadius;
	int m_fanCount;
	float m_fanSpread;
	float m_speed;
	bool m_clockwise;
	float m_timer = 0.f;
	int m_hour = 0;
};

class PendulumPattern : public BossPattern
{
public:
	PendulumPattern(Vec2 pivot, float length, float amplitudeDeg, float period, float dropInterval, float pelletSpeed, int shotCount, float shotSpread);
protected:
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;
private:
	static constexpr int BOB_SLOT = 0;
	static constexpr int PELLET_SLOT = 1;
	Vec2 m_pivot;
	float m_length;
	float m_amplitudeDeg;
	float m_period;
	float m_dropInterval;
	float m_pelletSpeed;
	int m_shotCount;
	float m_shotSpread;
	float m_swingTime = 0.f;
	float m_timer = 0.f;
	int m_drop = 0;
};

class TimeStopPattern : public BossPattern
{
public:
	TimeStopPattern(float runTime, float stopTime, float volleyInterval, float dialRadius, int ringCount, float ringRadius, float ringSpeed);
protected:
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;
private:
	void UpdateRunning();
	void UpdateStopped();
	void BeginStop();
	void EndStop();
	void SpawnTrap();
private:
	static constexpr int SPEAR_SLOT = 0;
	static constexpr int PELLET_SLOT = 1;
	static constexpr wstring_view STOP_HEART_KEY = L"Heart_Yellow";
	float m_runTime;
	float m_stopTime;
	float m_volleyInterval;
	float m_dialRadius;
	int m_ringCount;
	float m_ringRadius;
	float m_ringSpeed;
	float m_stateTime = 0.f;
	float m_volleyTimer = 0.f;
	bool m_stopped = false;
};
