#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "MapManager.h"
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
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 }, { WINDOW_WIDTH, 100 },
		L"TITLE  -  Press ENTER");
}
