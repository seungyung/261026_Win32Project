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

	//Button
	static constexpr Vec2 BUTTON_POS = { WINDOW_WIDTH / 2.f, 325.f };
	static constexpr Vec2 BUTTON_SIZE = { 120.f, 30.f };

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
