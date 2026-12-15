#include "Bullet.h"
#include "ResourceManager.h"

void Bullet::Update()
{
	Move();
}

void Bullet::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::White);

	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Bullet_Pellet");
	Utils::DrawTexture(hdc, tex, GetPos(), GetSize());
}

void Bullet::Stop()
{
	m_dir = { 0.f, 0.f };
}

void Bullet::Move()
{
	m_isMoving = m_dir.x != 0 || m_dir.y != 0;

	if (m_isMoving)
		Translate(m_dir.Normalized() * m_speed * fDT);
}
