#pragma once
#include "Character.h"
#include "BattleSettings.h"
#include "BulletAttack.h"

using std::make_unique;
using std::move;
using std::forward;
using std::unique_ptr;
using std::shared_ptr;
using std::vector;
using std::wstring;

enum class EnemyPhase
{
	One,
	Two,
};

class Enemy : public Character
{
public:
	Enemy(float maxHp) : Character(maxHp)
	{
		SetPos(Layout::DEFAULT_ENEMY_POS);
		SetSize(Layout::DEFAULT_ENEMY_SIZE);
	}
	virtual ~Enemy() = default;
public:
	void Update() override;
public:
	virtual wstring_view GetName() const = 0;
	BulletAttack* NextAttack();
	EnemyPhase GetPhase() const { return m_phase; }
	bool IsPhaseChanging() const { return m_phaseChangeTime > 0.f; }
protected:
	template<typename TPattern, typename... Args>
	BulletAttack& AddAttack(vector<shared_ptr<const BulletSpec>> bullets, Args&&... patternArgs)
	{
		auto pattern = make_unique<TPattern>(forward<Args>(patternArgs)...);
		m_attacks.push_back(make_unique<BulletAttack>(move(pattern), move(bullets)));
		return *m_attacks.back();
	}
	void SetPhaseTwo(float hpRatio) { m_phaseTwoHp = GetMaxHp() * hpRatio; }
	virtual void BuildPhaseTwo() {}
	float GetTime() const { return m_time; }
	Vec2 GetShakeOffset() const;
	bool IsHiddenByDeath() const;
	void DrawPhaseFlash(HDC hdc, Vec2 center) const;
private:
	int NextIndex();
	void CheckPhaseTwo();
	void EnterPhaseTwo();
protected:
	vector<unique_ptr<BulletAttack>> m_attacks;
	int m_selectedAttackIdx = -1;
	int m_turn = 0;
private:
	static constexpr float PHASE_CHANGE_TIME = 1.6f;
	static constexpr float DEATH_TIME = 1.2f;
	static constexpr float BLINK_INTERVAL = 0.08f;
	static constexpr float SHAKE_POWER = 4.f;
	static constexpr Vec2 FLASH_PADDING = { 10.f, 10.f };
	EnemyPhase m_phase = EnemyPhase::One;
	float m_phaseTwoHp = 0.f;
	float m_time = 0.f;
	float m_phaseChangeTime = 0.f;
	float m_deathTime = 0.f;
	vector<unique_ptr<BulletAttack>> m_retiredAttacks;
};
