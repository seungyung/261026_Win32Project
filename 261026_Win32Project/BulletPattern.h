#pragma once
#include "PatternContext.h"
#include "BattleSettings.h"

class Attack;
class Bullet;

class BulletPattern
{
public:
	virtual ~BulletPattern() = default;
public:
	void Start(const PatternContext& ctx, const Attack& attack);
	void Update();
	bool IsFinished() const;
public:
	virtual float GetDuration() const { return Rule::DEFAULT_DEFEND_TIME; }
	virtual Vec2 GetBoxSize() const { return Layout::DEFEND_BOX_SIZE; }
	virtual Vec2 GetPlayerStartPos() const { return Layout::DEFEND_BOX_POS; }
protected:
	virtual void OnStart() {}
	virtual void OnUpdate() = 0;
protected:
	Bullet* Fire(Vec2 pos, Vec2 velocity, int slot = 0);
	void FireRing(Vec2 center, int count, float speed, float startDeg = 0.f, int slot = 0);
	void FireFan(Vec2 from, Vec2 dir, int count, float spreadDeg, float speed, int slot = 0);
	Bullet* FireAimed(Vec2 from, float speed, int slot = 0);
	bool Every(float interval, float& timer);
	int SlotCount() const;
protected:
	float Elapsed() const { return m_time; }
	RECT BoxRect() const;
	Vec2 BoxCenter() const;
	Vec2 PlayerPos() const;
	Vec2 EnemyPos() const;
	float RandomRange(float minValue, float maxValue) const;
protected:
	PatternContext m_ctx;
private:
	const Attack* m_attack = nullptr;
	float m_time = 0.f;
};
