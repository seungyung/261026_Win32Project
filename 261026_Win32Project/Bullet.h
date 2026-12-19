#pragma once
#include "Object.h"
#include "SpawnInfo.h"

using std::vector;

class BulletSpec;
class Texture;

class Bullet final : public Object
{
public:
	Bullet(const BulletSpec& spec, const SpawnInfo& info);
	~Bullet() override;
	static void DestroyAll();
public:
	void Update() override;
	void Render(HDC hdc) override;
	void OnCollisionEnter(Collider* other) override;
public:
	const BulletDesc& GetDesc() const;
	int GetDamage() const { return GetDesc().damage; }
	Vec2 GetVelocity() const { return m_velocity; }
	void SetVelocity(Vec2 velocity) { m_velocity = velocity; }
	void SetTexture(Texture* texture) { m_texture = texture; }
	float GetAge() const { return m_age; }
	Object* GetTarget() const { return m_target; }
private:
	void BuildColliders();
	void ApplyRotation();
	bool IsOutOfScreen() const;
	Vec2 GetBoundSize() const;
	void Draw(HDC hdc) const;
private:
	const BulletSpec& m_spec;
	Vec2 m_velocity;
	float m_age = 0.f;
	BulletClip m_clip;
	MainBoxUI* m_box;
	Object* m_target;
	Texture* m_texture = nullptr;
	static vector<Bullet*> s_bullets;
};
