#pragma once
#include "BulletDesc.h"
#include "SpawnInfo.h"

using std::function;
using std::vector;
using std::move;
using std::shared_ptr;

class Bullet;
class Texture;

class BulletSpec
{
public:
	explicit BulletSpec(BulletDesc desc) : m_desc(move(desc)) {}
public:
	template<typename TMotion, typename... Args>
	BulletSpec& With(Args... args)
	{
		m_motions.push_back([=](auto& bullet) { bullet.template AddComponent<TMotion>(args...); });
		return *this;
	}
	Bullet* Spawn(const SpawnInfo& info) const;
	const BulletDesc& GetDesc() const { return m_desc; }
	Texture* GetTexture() const;
private:
	BulletDesc m_desc;
	vector<function<void(Bullet&)>> m_motions;
	mutable Texture* m_texture = nullptr;
};

using BulletSpecPtr = shared_ptr<const BulletSpec>;
