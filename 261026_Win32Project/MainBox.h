#pragma once
#include "pch.h"
#include "Object.h"

class MainBox : public Object
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetTarget(Vec2 pos, Vec2 size) 
	{
		m_targetPos = pos;
		m_targetSize = size;
	};
	void SnapToTarget()
	{
		SetPos(m_targetPos);
		SetSize(m_targetSize);
	}
	bool IsArrived();
	RECT GetInnerRect();
private:
	static constexpr int BORDER = 1;
	Vec2 m_targetPos;
	Vec2 m_targetSize;
	//Drawing¿ë »ó¼ö
};
