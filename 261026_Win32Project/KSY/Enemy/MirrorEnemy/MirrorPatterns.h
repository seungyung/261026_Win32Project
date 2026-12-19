#pragma once
#include "KSY/Enemy/BossPattern.h"

using std::vector;

struct MirrorAxis
{
	bool x = false;
	bool y = false;
};

class MirrorRainPattern : public BossPattern
{
public:
	MirrorRainPattern(float interval, bool sideways);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	void DropVertical();
	void DropSideways();
	void FireIfClear(Vec2 pos, Vec2 dir);
private:
	static constexpr float EDGE = 8.f;
	static constexpr float SAFE_DISTANCE = 18.f;
	float m_interval;
	bool m_sideways;
	float m_timer = 0.f;
	int m_count = 0;
};

class ReflectionPattern : public BossPattern
{
public:
	ReflectionPattern(vector<MirrorAxis> axes, float fireInterval, float pelletSpeed, int fanCount);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	Vec2 Reflect(Vec2 pos, MirrorAxis axis) const;
private:
	static constexpr float START_X = 55.f;
	static constexpr float START_Y = 28.f;
	static constexpr float FAN_SPREAD = 28.f;
	vector<MirrorAxis> m_axes;
	float m_fireInterval;
	float m_pelletSpeed;
	int m_fanCount;
	float m_timer = 0.f;
	int m_next = 0;
};

class KaleidoFanPattern : public BossPattern
{
public:
	KaleidoFanPattern(int count, float spreadDeg, float speed, float interval);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	static constexpr float START_Y = 30.f;
	int m_count;
	float m_spreadDeg;
	float m_speed;
	float m_interval;
	float m_timer = 0.f;
	int m_volley = 0;
};

class ShatterPattern : public BossPattern
{
public:
	ShatterPattern(float seedInterval, float fuse, int shardCount, float shardSpeed);
protected:
	void OnStart() override;
	void OnUpdate() override;
private:
	void PlantSeed();
	void UpdateSeeds();
private:
	struct PendingSeed
	{
		Vec2 pos;
		float remain;
	};
	static constexpr float BOX_MARGIN = 14.f;
	static constexpr float SAFE_DISTANCE = 40.f;
	static constexpr int SEED_SLOT = 0;
	static constexpr int SHARD_SLOT = 1;
	float m_seedInterval;
	float m_fuse;
	int m_shardCount;
	float m_shardSpeed;
	float m_timer = 0.f;
	vector<PendingSeed> m_seeds;
};
