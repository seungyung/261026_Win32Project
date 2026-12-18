#pragma once
#include <optional>
#include "BulletPattern.h"
#include "BulletSpec.h"

using std::unique_ptr;
using std::vector;
using std::optional;
using std::move;

class Attack
{
public:
	Attack(unique_ptr<BulletPattern> pattern, vector<BulletSpecPtr> bullets)
		: m_pattern(move(pattern)), m_bullets(move(bullets)) {}
public:
	void Start(const PatternContext& ctx) { m_pattern->Start(ctx, *this); }
	void Update() { m_pattern->Update(); }
	void End();
	bool IsFinished() const { return m_pattern->IsFinished(); }
public:
	Bullet* SpawnBullet(const PatternContext& ctx, int slot, Vec2 pos, Vec2 velocity) const;
	int GetSlotCount() const { return (int)m_bullets.size(); }
	float GetDuration() const { return m_duration.value_or(m_pattern->GetDuration()); }
	Vec2 GetBoxSize() const { return m_boxSize.value_or(m_pattern->GetBoxSize()); }
	Vec2 GetPlayerStartPos() const { return m_pattern->GetPlayerStartPos(); }
public:
	Attack& Clip(BulletClip clip) { m_clip = clip; return *this; }
	Attack& BoxSize(Vec2 size) { m_boxSize = size; return *this; }
	Attack& Duration(float seconds) { m_duration = seconds; return *this; }
private:
	unique_ptr<BulletPattern> m_pattern;
	vector<BulletSpecPtr> m_bullets;
	optional<BulletClip> m_clip;
	optional<Vec2> m_boxSize;
	optional<float> m_duration;
};
