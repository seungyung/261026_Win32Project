#pragma once

namespace Layout
{
	static constexpr Vec2 CENTER = { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };

	//Main Box
	static constexpr Vec2 MENU_BOX_POS = { WINDOW_WIDTH / 2.f, 205.f };
	static constexpr Vec2 MENU_BOX_SIZE = { 560.f, 110.f };
	static constexpr Vec2 DEFEND_BOX_POS = MENU_BOX_POS;
	static constexpr Vec2 DEFEND_BOX_SIZE = { 155.f, 110.f };

	//HUD
	static constexpr float HP_ROW_Y = 290.f;
	static constexpr Vec2 HPBAR_POS = { WINDOW_WIDTH / 2.f, HP_ROW_Y };
	static constexpr Vec2 HPBAR_SIZE = { 80.f, 15.f };
	static constexpr float HPFILL_START_X = HPBAR_POS.x - HPBAR_SIZE.x / 2.f;
	static constexpr Vec2 HP_TEXT_SIZE = { 30.f, 15.f };
	static constexpr Vec2 HP_TEXT_POS = { HPFILL_START_X - 5.f - HP_TEXT_SIZE.x, HP_ROW_Y - HP_TEXT_SIZE.y / 2.f };
	static constexpr Vec2 HPBAR_TEXT_SIZE = { 80.f, 15.f };
	static constexpr Vec2 HPBAR_TEXT_POS = { HPBAR_POS.x + HPBAR_SIZE.x / 2.f + 5.f, HP_ROW_Y - HPBAR_TEXT_SIZE.y / 2.f };

	//언더테일은 640x480 화면 기준으로 FIGHT / ACT / ITEM / MERCY 버튼이 각각 약 
// 110x42 픽셀이고, 화면 하단(y 약 432)에 4개가 가로로 고르게 배치돼 있어요.
// 버튼 사이 간격은 약 45~50px입니다.공식 수치가 아니라 스크린샷 기준 근사치예요.

//	640x480 기준 근사치(왼쪽 위 좌표, 각 110x42)예요.

//	FIGHT: (32, 432)
//	ACT : (185, 432)
//	ITEM : (345, 432)
//	MERCY : (500, 432)

	//Button
	static constexpr Vec2 BUTTON1_POS = { 32, 432 };
	static constexpr Vec2 BUTTON2_POS = { 185, 432 };
	static constexpr Vec2 BUTTON3_POS = { 345, 432 };
	static constexpr Vec2 BUTTON4_POS = { 500, 432 };
	static constexpr Vec2 BUTTON_SIZE = { 110.f, 42.f };

	//Enemy
	static constexpr Vec2 DEFAULT_ENEMY_POS = { WINDOW_WIDTH / 2.f, 70.f };
	static constexpr Vec2 DEFAULT_ENEMY_SIZE = { 60.f, 60.f };
	static constexpr Vec2 DEFAULT_ENEMY_DEADTEXT_SIZE = { 200.f, 30.f };
	static constexpr std::wstring_view DEFAULT_ENEMY_DEADTEXT = L"Dead!";

	//Player
	static constexpr Vec2 DEFAULT_PLAYER_POS = { WINDOW_WIDTH / 2.f, 205.f };
	static constexpr Vec2 DEFAULT_PLAYER_SIZE = { 12.f, 12.f };
}

namespace Rule
{
	static constexpr float DEFAULT_DEFEND_TIME = 5.f;
}
