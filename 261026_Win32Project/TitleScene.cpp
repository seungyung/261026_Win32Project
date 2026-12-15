#include "pch.h"
#include "TitleScene.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "MapManager.h"
#include "Enums.h"

void TitleScene::Init()
{
}

void TitleScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER))
	{
		GET_SINGLE(MapManager)->StartRun();
	}
}

void TitleScene::OnRender(HDC hdc)
{
	{
		GDISelector font(hdc, FontType::TITLE);
		Vec2 pos = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
		Vec2 size = { WINDOW_WIDTH, 300 };

		Utils::DrawTextColorBox(
			hdc,
			pos,
			size,
			L"BARD KNIGHT",
			Colors::White
		);
	}

	{
		GDISelector font(hdc, FontType::TITLE);
		Vec2 pos = { WINDOW_WIDTH / 2 + 100, WINDOW_HEIGHT / 2 };
		Vec2 size = { WINDOW_WIDTH, 300 };

		Utils::DrawTextColorBox(
			hdc,
			pos,
			size,
			L"¢¾",
			Colors::Red
		);
	}

	{
		GDISelector font(hdc, FontType::SUBTITLE);
		Vec2 pos = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 + 30 };
		Vec2 size = { WINDOW_WIDTH, 50 };

		Utils::DrawTextColorBox(
			hdc,
			pos,
			size,
			L"Press the Enter.",
			Colors::Gray
		);
	}
}