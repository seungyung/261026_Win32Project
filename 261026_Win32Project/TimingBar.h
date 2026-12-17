#pragma once
#include "ActionCommand.h"

class TimingBar : public ActionCommand
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	float GetMultiplier() const override;
	void Start() override;
private:
	static constexpr Vec2 TARGET_SIZE = { 16.f, HEIGHT - 8.f };
	static constexpr Vec2 CURSOR_SIZE = { 6.f, HEIGHT + 8.f };
	static constexpr float HALF = WIDTH / 2;
	static constexpr float SPEED = 150.f;
	static constexpr float BLINK_INTERVAL = 0.065f;

	bool m_isBlinkFlip = false;
	float m_curBlinkTime = 0.f;
	float m_accuracy = -1.f;
	float m_progress = -1.f;
};