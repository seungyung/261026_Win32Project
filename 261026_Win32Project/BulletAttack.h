#pragma once
#include <optional>
#include "BulletPattern.h"
#include "BulletSpec.h"

using std::unique_ptr;
using std::shared_ptr;
using std::vector;
using std::optional;
using std::move;

class BulletAttack
{
public:
	BulletAttack(unique_ptr<BulletPattern> pattern, vector<shared_ptr<const BulletSpec>> bullets)
		: m_pattern(move(pattern)), m_bullets(move(bullets)) {}
public:
	void Start(const PatternContext& ctx) { m_pattern->Start(ctx, m_bullets, m_clip); }
	void Update() { m_pattern->Update(); }
	void End();
	bool IsFinished() const { return m_pattern->Elapsed() >= GetDuration(); }
public:
	int GetSlotCount() const { return (int)m_bullets.size(); }
	float GetDuration() const { return m_duration.value_or(m_pattern->GetDuration()); }
	Vec2 GetBoxSize() const { return m_boxSize.value_or(m_pattern->GetBoxSize()); }
	Vec2 GetPlayerStartPos() const { return m_pattern->GetPlayerStartPos(); }
public:
	BulletAttack& Clip(BulletClip clip) { m_clip = clip; return *this; }
	BulletAttack& BoxSize(Vec2 size) { m_boxSize = size; return *this; }
	BulletAttack& Duration(float seconds) { m_duration = seconds; return *this; }
private:
	unique_ptr<BulletPattern> m_pattern;
	vector<shared_ptr<const BulletSpec>> m_bullets;
	optional<BulletClip> m_clip;
	optional<Vec2> m_boxSize;
	optional<float> m_duration;
};
