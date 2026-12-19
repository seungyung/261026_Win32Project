#include "Bullet.h"
#include "BulletSpec.h"
#include "CircleCollider.h"
#include "BoxCollider.h"
#include "MainBoxUI.h"
#include "Player.h"

using std::erase;

vector<Bullet*> Bullet::s_bullets;

Bullet::Bullet(const BulletSpec& spec, const SpawnInfo& info)
	: m_spec(spec)
	, m_velocity(info.velocity)
	, m_clip(info.clip)
	, m_box(info.box)
	, m_target(info.target)
{
	SetPos(info.pos);
	SetSize(GetDesc().size);
	BuildColliders();
	if (GetDesc().rotation == BulletRotation::FaceVelocity)
		ApplyRotation();
	s_bullets.push_back(this);
}

Bullet::~Bullet()
{
	erase(s_bullets, this);
}

void Bullet::DestroyAll()
{
	for (Bullet* bullet : s_bullets)
	{
		bullet->SetActive(false);
		bullet->Destroy();
	}
}

const BulletDesc& Bullet::GetDesc() const
{
	return m_spec.GetDesc();
}

void Bullet::BuildColliders()
{
	for (const HitShape& shape : GetDesc().shapes)
	{
		Collider* collider = nullptr;
		if (shape.type == ColliderType::Circle)
			collider = AddComponent<CircleCollider>(shape.size.x / 2.f);
		else
			collider = AddComponent<BoxCollider>(shape.size);
		collider->SetOffset(shape.offset);
		collider->SetTrigger(true);
	}
}

void Bullet::Update()
{
	m_age += fDT;
	if (m_age >= GetDesc().lifeTime || IsOutOfScreen())
	{
		Destroy();
		return;
	}
	Translate(m_velocity * fDT);
	ApplyRotation();
}

void Bullet::ApplyRotation()
{
	const BulletDesc& desc = GetDesc();
	switch (desc.rotation)
	{
	case BulletRotation::FaceVelocity:
		if (m_velocity.LengthSquared() > 0.f)
			SetAngle(RadToDeg(m_velocity.Angle()));
		break;
	case BulletRotation::Spin:
		Rotate(desc.spinSpeed * fDT);
		break;
	case BulletRotation::Fixed:
		break;
	}
}

bool Bullet::IsOutOfScreen() const
{
	float margin = GetDesc().cullMargin;
	Vec2 pos = GetPos();
	return pos.x < -margin || pos.x > WINDOW_WIDTH + margin
		|| pos.y < -margin || pos.y > WINDOW_HEIGHT + margin;
}

Vec2 Bullet::GetBoundSize() const
{
	if (GetAngle() == 0.f)
		return GetSize();
	float diagonal = GetSize().Length();
	return { diagonal, diagonal };
}

void Bullet::Render(HDC hdc)
{
	if (m_clip == BulletClip::Free || m_box == nullptr)
	{
		Draw(hdc);
		return;
	}
	RECT box = m_box->GetInnerRect();
	RECT self = Utils::MakeRect(GetPos(), GetBoundSize());
	RECT overlap;
	if (!::IntersectRect(&overlap, &box, &self))
		return;
	if (::EqualRect(&overlap, &self))
	{
		Draw(hdc);
		return;
	}
	int saved = ::SaveDC(hdc);
	::IntersectClipRect(hdc, box.left, box.top, box.right, box.bottom);
	Draw(hdc);
	::RestoreDC(hdc, saved);
}

void Bullet::Draw(HDC hdc) const
{
	Texture* texture = m_texture != nullptr ? m_texture : m_spec.GetTexture();
	Utils::DrawTextureRotated(hdc, texture, GetPos(), GetSize(), GetAngle());
}

void Bullet::OnCollisionEnter(Collider* other)
{
	if (dynamic_cast<Player*>(other->GetOwner()) == nullptr)
		return;
	if (GetDesc().destroyOnHit)
		Destroy();
}
