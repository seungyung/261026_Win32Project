#pragma once
#include "Object.h"

class ActionCommand : public Object
{
public:
	virtual void Update() = 0;
	virtual void Render(HDC hdc);
public:
	virtual void Start() = 0;
	virtual float GetMultiplier() const = 0;
	bool IsDone() const{ return m_done; }
protected:
	static constexpr float WIDTH = 240.f;
	static constexpr float HEIGHT = 60.f;
protected:
	bool m_done = true;
	//UI
protected:
	static constexpr Vec2 m_outLineSize = { WIDTH, HEIGHT };
};

