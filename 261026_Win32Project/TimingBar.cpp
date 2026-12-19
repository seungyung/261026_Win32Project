#include "pch.h"
#include "SoundManager.h"
#include "TimingBar.h"

using std::fabs;

void TimingBar::Update()
{
	if (!m_done)
	{
		m_progress += SPEED * fDT;
		if (GET_KEYDOWN(Key::ENTER))
		{
			m_accuracy = 1.f - fabs(m_progress) / HALF;
			GET_SINGLE(SoundManager)->Play("Battle_AttackSwing", 0.45f);
			if (m_accuracy >= 0.f)
			{
				bool perfect = fabs(m_progress) <= TARGET_SIZE.x * 0.5f;
				GET_SINGLE(SoundManager)->Play(perfect ? "Battle_AttackPerfect" : "Battle_AttackHit");
			}
			m_done = true;
		}
		else if (m_progress > HALF)
		{
			m_progress = HALF;
			m_accuracy = -1.f;
			m_done = true;
		}
	}
	else
	{
		if (m_curBlinkTime < BLINK_INTERVAL)
			m_curBlinkTime += fDT;
		else
		{
			m_curBlinkTime = 0.f;
			m_isBlinkFlip = !m_isBlinkFlip;
		}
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
		Utils::DrawRect(hdc, pos, TARGET_SIZE);
	}

	//cursor draw
	if (m_done)
	{
		GDISelector pen(hdc, m_isBlinkFlip ? PenType::Black : PenType::White1);
		GDISelector brush(hdc, m_isBlinkFlip ? BrushType::White : BrushType::Black);
		Utils::DrawRect(hdc, { pos.x + m_progress, pos.y }, CURSOR_SIZE);
	}
	else
	{
		GDISelector pen(hdc, PenType::Black);
		GDISelector brush(hdc, BrushType::White);
		Utils::DrawRect(hdc, { pos.x + m_progress, pos.y }, CURSOR_SIZE);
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