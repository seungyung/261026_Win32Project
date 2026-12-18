#pragma once
#include "Character.h"
#include "BattleSettings.h"
#include "Attack.h"

using std::make_unique;
using std::move;
using std::forward;
using std::unique_ptr;
using std::vector;
using std::wstring;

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
	virtual wstring_view GetName() const = 0;
	Attack* NextAttack();
protected:
	template<typename TPattern, typename... Args>
	Attack& AddAttack(vector<BulletSpecPtr> bullets, Args&&... patternArgs)
	{
		auto pattern = make_unique<TPattern>(forward<Args>(patternArgs)...);
		m_attacks.push_back(make_unique<Attack>(move(pattern), move(bullets)));
		m_attackBag.clear();
		return *m_attacks.back();
	}
	virtual int SelectAttackIndex();
protected:
	vector<unique_ptr<Attack>> m_attacks;
	int m_turn = 0;
private:
	vector<int> m_attackBag;
};
