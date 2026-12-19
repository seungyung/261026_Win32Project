#pragma once
#include <optional>
#include "PatternContext.h"
#include "BattleSettings.h"
#include "BulletSpec.h"

using std::optional;
using std::shared_ptr;
using std::vector;

class Bullet;

class BulletPattern
{
public:
	virtual ~BulletPattern() = default;
public:
	void Start(const PatternContext& ctx, const vector<shared_ptr<const BulletSpec>>& bullets, optional<BulletClip> clip);
	void Update();
	void End() { OnEnd(); }
	float Elapsed() const { return m_time; }
public:
	virtual float GetDuration() const { return Rule::DEFAULT_DEFEND_TIME; }
	virtual Vec2 GetBoxSize() const { return Layout::DEFEND_BOX_SIZE; }
	virtual Vec2 GetPlayerStartPos() const { return Layout::DEFEND_BOX_POS; }
protected:
	virtual void OnStart() {}
	virtual void OnUpdate() = 0;
	virtual void OnEnd() {}
protected:
	Bullet* Fire(Vec2 pos, Vec2 velocity, int slot = 0);
	void FireRing(Vec2 center, int count, float speed, float startDeg = 0.f, int slot = 0);
	void FireFan(Vec2 from, Vec2 dir, int count, float spreadDeg, float speed, int slot = 0);
	Bullet* FireAimed(Vec2 from, float speed, int slot = 0);
	bool Every(float interval, float& timer);
	int SlotCount() const;
protected:
	RECT BoxRect() const;
	Vec2 BoxCenter() const;
	Vec2 PlayerPos() const;
	Vec2 EnemyPos() const;
protected:
	PatternContext m_ctx;
private:
	const vector<shared_ptr<const BulletSpec>>* m_bullets = nullptr;
	optional<BulletClip> m_clip;
	float m_time = 0.f;
};
