#pragma once
#include "ActionCommand.h"

class TimingBar : public ActionCommand
{
public:
	void Update() override;
	void Render(HDC hdc) override;
	void Start() override;
	float GetMultiplier() const override;
private:
	static constexpr float HALF = WIDTH / 2;
	static constexpr float SPEED = 150.f;
	float m_accuracy = -1.f;
	float m_progress = -1.f;

	static constexpr Vec2 m_targetSize = { 16.f, HEIGHT - 8.f };
	static constexpr Vec2 m_cursorSize = { 6.f, HEIGHT + 8.f };
};