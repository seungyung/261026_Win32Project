#include "pch.h"
#include "Player.h"
#include "CircleCollider.h"
#include "MainBoxUI.h"
#include "BattleSettings.h"
#include "ResourceManager.h"

Player::Player() : Character(MAX_HP)
{
	AddComponent<CircleCollider>(RADIUS);
}

void Player::Update()
{
	Move();
	KeepInMainBox();
}

void Player::Render(HDC hdc)
{
	GDISelector pen(hdc, PenType::Red);
	GDISelector brush(hdc, BrushType::Red);

	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");
	Utils::DrawTexture(hdc, tex, GetPos(), GetSize());
}

void Player::Move()
{
	Vec2 dir;

	if (GET_KEY(Key::A)) dir.x -= 1;
	if (GET_KEY(Key::D)) dir.x += 1;
	if (GET_KEY(Key::W)) dir.y -= 1;
	if (GET_KEY(Key::S)) dir.y += 1;

	m_isMoving = dir.x != 0 || dir.y != 0;
	
	if (m_isMoving)
		Translate(dir.Normalized() * DEFAULT_SPEED * fDT);

}

void Player::KeepInMainBox()
{
	RECT in = m_mainBox->GetInnerRect();
	Vec2 half = GetSize() / 2.f;
	Vec2 pos = GetPos();

	pos.x = clamp(pos.x, in.left + half.x, in.right - half.x);
	pos.y = clamp(pos.y, in.top + half.y, in.bottom - half.x);
	
	SetPos(pos);
}
