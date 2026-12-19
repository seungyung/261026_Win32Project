#pragma once
#include "KSY/Enemy/BossPattern.h"
#include "Player.h"

class HeartModePattern : public BossPattern
{
public:
	explicit HeartModePattern(HeartMode heartMode) : m_heartMode(heartMode) {}
protected:
	void OnStart() override;
	void OnEnd() override;
	virtual void OnBegin() {}
private:
	void ApplyHeart(HeartMode mode);
private:
	HeartMode m_heartMode;
};

class SpearWallPattern : public HeartModePattern
{
public:
	SpearWallPattern(HeartMode heartMode, float interval, int spearCount, int gapSize, bool alternateSides);
protected:
	void OnBegin() override;
	void OnUpdate() override;
private:
	void FireWall(bool fromLeft);
private:
	static constexpr float EDGE = 16.f;
	static constexpr float SAFE_DISTANCE = 22.f;
	float m_interval;
	int m_spearCount;
	int m_gapSize;
	bool m_alternateSides;
	float m_timer = 0.f;
	int m_wave = 0;
};

class LanceThrustPattern : public HeartModePattern
{
public:
	LanceThrustPattern(HeartMode heartMode, float interval, int spearCount, float outset);
protected:
	void OnBegin() override;
	void OnUpdate() override;
private:
	Vec2 RandomEdgePoint() const;
private:
	float m_interval;
	int m_spearCount;
	float m_outset;
	float m_timer = 0.f;
};
