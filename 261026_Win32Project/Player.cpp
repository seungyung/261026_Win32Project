#include "Player.h"
#include "SoundManager.h"
#include "CircleCollider.h"
#include "MainBoxUI.h"
#include "BattleSettings.h"
#include "ResourceManager.h"
#include "Bullet.h"

Player::Player() : Character(MAX_HP)
{
	AddComponent<CircleCollider>(RADIUS);
}

void Player::Update()
{
	if (m_invincibleTime > 0.f)
		m_invincibleTime -= fDT;
	Move();
	KeepInMainBox();
}

void Player::Render(HDC hdc)
{
	if (IsInvincible() && (int)(m_invincibleTime / BLINK_INTERVAL) % 2 == 1)
		return;

	GDISelector pen(hdc, PenType::Red);
	GDISelector brush(hdc, BrushType::Red);

	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(m_heartKey);
	Utils::DrawTexture(hdc, tex, GetPos(), GetSize());
}

void Player::OnCollisionEnter(Collider* other)
{
	if (IsInvincible())
		return;
	Bullet* bullet = dynamic_cast<Bullet*>(other->GetOwner());
	if (bullet == nullptr)
		return;
	TakeDamage((float)bullet->GetDamage());
	GET_SINGLE(SoundManager)->Play(IsDead() ? "Player_Death" : "Player_Damage");
	m_invincibleTime = Rule::INVINCIBLE_TIME;
}

void Player::OnCollisionStay(Collider* other)
{
	OnCollisionEnter(other);
}

void Player::SetHeartMode(HeartMode mode)
{
	m_heartMode = mode;
	m_chargeDir = {};
	m_heartKey = mode == HeartMode::Charge ? CHARGE_HEART_KEY : DEFAULT_HEART_KEY;
}

void Player::Move()
{
	if (m_heartMode == HeartMode::Charge)
	{
		MoveCharge();
		return;
	}
	Vec2 dir;

	if (GET_KEY(Key::A)) dir.x -= 1;
	if (GET_KEY(Key::D)) dir.x += 1;
	if (GET_KEY(Key::W)) dir.y -= 1;
	if (GET_KEY(Key::S)) dir.y += 1;

	m_isMoving = dir.x != 0 || dir.y != 0;
	
	if (m_isMoving)
		Translate(dir.Normalized() * DEFAULT_SPEED * fDT);

}

void Player::MoveCharge()
{
	if (GET_KEYDOWN(Key::A)) m_chargeDir = { -1.f, 0.f };
	if (GET_KEYDOWN(Key::D)) m_chargeDir = { 1.f, 0.f };
	if (GET_KEYDOWN(Key::W)) m_chargeDir = { 0.f, -1.f };
	if (GET_KEYDOWN(Key::S)) m_chargeDir = { 0.f, 1.f };
	m_isMoving = m_chargeDir.LengthSquared() > 0.f;
	Translate(m_chargeDir * CHARGE_SPEED * fDT);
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
