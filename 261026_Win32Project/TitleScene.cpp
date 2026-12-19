#include "pch.h"
#include "TitleScene.h"
#include "MapManager.h"
#include "SoundManager.h"
#include "ResourceManager.h"
#include "Texture.h"

namespace
{
	HFONT CreateTitleFont(int height)
	{
		return CreateFontW(-height, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
			DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"Consolas");
	}
}

TitleScene::~TitleScene()
{
	if (m_logoFont) DeleteObject(m_logoFont);
	if (m_promptFont) DeleteObject(m_promptFont);
}

void TitleScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\BGM\\BGM_Title_V2.ogg");

	m_elapsed = 0.0;
	if (!m_logoFont) m_logoFont = CreateTitleFont(64);
	if (!m_promptFont) m_promptFont = CreateTitleFont(17);
}

void TitleScene::OnUpdate()
{
	m_elapsed += fDT;

	if (GET_KEYDOWN(Key::ENTER))
	{
		GET_SINGLE(SoundManager)->Play("UI_GameStart");
		GET_SINGLE(MapManager)->StartRun();
	}
}

void TitleScene::OnRender(HDC hdc)
{
	const int centerX = WINDOW_WIDTH / 2;
	const double pulse = std::sin(m_elapsed * 3.0);
	const int shade = 160 + static_cast<int>(56 * pulse);
	const int state = SaveDC(hdc);
	if (!state) return;

	SetBkMode(hdc, TRANSPARENT);
	SetTextAlign(hdc, TA_CENTER | TA_TOP);
	SelectObject(hdc, m_logoFont);
	SetTextColor(hdc, RGB(250, 250, 250));
	TextOutW(hdc, centerX, 121, TITLE_NAME, lstrlenW(TITLE_NAME));

	Texture* heart = GET_SINGLE(ResourceManager)->GetTexture(L"Heart");
	if (heart)
	{
		const Vec2 size = { heart->GetWidth() * 2.f, heart->GetHeight() * 2.f };
		const float heartY = 98.f + static_cast<float>(std::round(2 * pulse));
		Utils::DrawTexture(hdc, heart, { static_cast<float>(centerX), heartY }, size);
	}

	SelectObject(hdc, m_promptFont);
	SetTextColor(hdc, RGB(shade, shade, shade));
	TextOutW(hdc, centerX, 218, L"[ PRESS ENTER ]", 15);
	RestoreDC(hdc, state);
}
