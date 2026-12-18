#pragma once
#include "pch.h"
#include "Scene.h"

class TitleScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	~TitleScene();
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	double m_elapsed = 0.0;
	HFONT m_logoFont = nullptr;
	HFONT m_promptFont = nullptr;
};

