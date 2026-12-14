#include "pch.h"
#include "TimingBar.h"

void TimingBar::Update()
{
	if (m_done)
		return;

	m_progress += SPEED * fDT;
	if (GET_KEYDOWN(Key::ENTER))
	{
		m_accuracy = 1.f - std::fabs(m_progress) / HALF;
		//m_accuracy = std::clamp(m_accuracy, 0.f, 1.f);
		m_done = true;
	}
	else if (m_progress > HALF)
	{	
		m_progress = HALF;
		m_accuracy = -1.f;
		m_done = true;
	}
}

void TimingBar::Render(HDC hdc)
{
	ActionCommand::Render(hdc);

	Vec2 pos = GetPos();
	//target draw
	{
		GDISelector pen(hdc, PenType::Green);
		GDISelector brush(hdc, BrushType::Green);
		Utils::DrawRect(hdc, pos, m_targetSize);
	}

	//cursor draw
	{
		GDISelector pen(hdc, m_done ? PenType::Yellow1 : PenType::White1);
		GDISelector brush(hdc, m_done ? BrushType::Yellow : BrushType::White);
		Utils::DrawRect(hdc, {pos.x + m_progress, pos.y}, m_cursorSize);
	}
}

float TimingBar::GetMultiplier() const
{
	return m_accuracy;
}

void TimingBar::Start()
{
	m_progress = -HALF;
	m_accuracy = -1.f;
	m_done = false;
}