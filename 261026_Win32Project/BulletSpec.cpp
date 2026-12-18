#include "pch.h"
#include "BulletSpec.h"
#include "Bullet.h"
#include "Scene.h"
#include "ResourceManager.h"

Bullet* BulletSpec::Spawn(const SpawnInfo& info) const
{
	Bullet* bullet = info.scene->AddObject<Bullet>(Layer::Bullet, *this, info);
	for (const auto& attach : m_motions)
		attach(*bullet);
	return bullet;
}

Texture* BulletSpec::GetTexture() const
{
	if (m_texture == nullptr)
		m_texture = GET_SINGLE(ResourceManager)->GetTexture(m_desc.textureKey);
	return m_texture;
}
