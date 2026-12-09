#include "pch.h"
#include "GameScene.h"
#include "SceneManager.h"
#include "MapManager.h"

void GameScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
	else if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(MapManager)->CompleteStage();
}

void GameScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(
		hdc,
		{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
		{ WINDOW_WIDTH, 40 },
		L"GAME SCENE"
	);
}

void GameScene::Init()
{
}
