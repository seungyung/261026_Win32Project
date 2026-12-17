#pragma once

using std::wstring_view;

namespace Layout
{
	static constexpr Vec2 CENTER = { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };

	static constexpr float ATTACKRESULT_VIEWTIME = 1.f;

	//Main Box
	static constexpr Vec2 MENU_BOX_POS = { WINDOW_WIDTH / 2.f, 210.f };
	static constexpr Vec2 MENU_BOX_SIZE = { 580.f, 120.f };
	static constexpr Vec2 DEFEND_BOX_POS = MENU_BOX_POS;
	static constexpr Vec2 DEFEND_BOX_SIZE = { 155.f, 110.f };

	static constexpr int CHOICE_ROW = 3;
	static constexpr int CHOICE_COL = 2;
	static constexpr int CHOICE_COUNT = CHOICE_ROW * CHOICE_COL;
	static constexpr Vec2 CHOICE_ORIGIN = { 70.f, 30.f };
	static constexpr Vec2 CHOICE_STEP = { 260.f, 30.f };
	static constexpr Vec2 CHOICE_TEXT_SIZE = { 200.f, 26.f };
	static constexpr float CHOICE_BULLET_GAP = 18.f;
	static constexpr float CHOICE_HEART_GAP = 36.f;
	static constexpr const wchar_t* CHOICE_BULLET = L"*";
	static constexpr COLORREF CHOICE_COLOR_DEFAULT = Colors::White;
	static constexpr COLORREF CHOICE_COLOR_SELECT = Colors::Yellow;
	static constexpr COLORREF CHOICERESULT_COLOR_DEFAULT = Colors::White;

	//Tooltip
	static constexpr Vec2 TOOLTIP_BOX_SIZE = { 130.f, 110.f };
	static constexpr Vec2 TOOLTIP_BOX_POS = { MENU_BOX_POS.x + MENU_BOX_SIZE.x / 2.f - TOOLTIP_BOX_SIZE.x / 2.f, 80.f };
	static constexpr float TOOLTIP_PADDING = 8.f;
	static constexpr Vec2 TOOLTIP_TEXT_SIZE = { TOOLTIP_BOX_SIZE.x - TOOLTIP_PADDING * 2.f, TOOLTIP_BOX_SIZE.y - TOOLTIP_PADDING * 2.f };
	static constexpr COLORREF TOOLTIP_COLOR = Colors::White;

	//HUD
	static constexpr float HP_ROW_Y = 292.f;
	static constexpr Vec2 HPBAR_POS = { WINDOW_WIDTH / 2.f, HP_ROW_Y };
	static constexpr Vec2 HPBAR_SIZE = { 80.f, 15.f };
	static constexpr float HPFILL_START_X = HPBAR_POS.x - HPBAR_SIZE.x / 2.f;
	static constexpr Vec2 HP_TEXT_SIZE = { 30.f, 15.f };
	static constexpr Vec2 HP_TEXT_POS = { HPFILL_START_X - 5.f - HP_TEXT_SIZE.x, HP_ROW_Y - HP_TEXT_SIZE.y / 2.f };
	static constexpr Vec2 HPBAR_TEXT_SIZE = { 80.f, 15.f };
	static constexpr Vec2 HPBAR_TEXT_POS = { HPBAR_POS.x + HPBAR_SIZE.x / 2.f + 5.f, HP_ROW_Y - HPBAR_TEXT_SIZE.y / 2.f };

	//Button
	enum class ButtonType
	{
		ACTION = 0,
		BAG = 1
	};
	static constexpr int BUTTON_COUNT = 2;
	static constexpr float BUTTON_ROW_Y = 330.f;
	static constexpr Vec2 BUTTON_SIZE = { 120.f, 34.f };
	static constexpr float BUTTON_AREA_LEFT = MENU_BOX_POS.x - MENU_BOX_SIZE.x / 2.f;
	static constexpr float BUTTON_AREA_WIDTH = MENU_BOX_SIZE.x;

	static constexpr const wchar_t* BUTTON_TEXTS[BUTTON_COUNT] = { L"공격", L"가방" };
	static constexpr Vec2 BUTTON_ICONWITHTEXT_OFFSET{ 10.f, 0.f };
	static constexpr Vec2 BUTTON_ICON_OFFSET = { -30.f, 0.f };

	//Enemy
	static constexpr Vec2 DEFAULT_ENEMY_POS = { WINDOW_WIDTH / 2.f, 70.f };
	static constexpr Vec2 DEFAULT_ENEMY_SIZE = { 60.f, 60.f };
	static constexpr Vec2 DEFAULT_ENEMY_DEADTEXT_SIZE = { 200.f, 30.f };
	static constexpr wstring_view DEFAULT_ENEMY_DEADTEXT = L"Dead!";

	//Player
	static constexpr Vec2 DEFAULT_PLAYER_POS = MENU_BOX_POS;
	static constexpr Vec2 DEFAULT_PLAYER_SIZE = { 12.f, 12.f };
}

namespace Rule
{
	static constexpr float DEFAULT_DEFEND_TIME = 5.f;
}
