#pragma once
enum class Layer
{
	BackGround,
	Default,
	Enemy,
	Player,
	Bullet,
	Effect,
	UI,
	END,
};

enum class BrushType
{
	Red,
	DarkRed,
	Yellow,
	Green,
	Pink,
	White,
	Gray,
	Black,
	Hollow,
	END
};
enum class PenType
{
	Red,
	DarkRed,
	Orange2,
	Yellow1,
	Yellow2,
	Green,
	White1,
	White2,
	White3,
	Gray,
	Black,
	END
};
enum class FontType
{
	TITLE,
	SUBTITLE,
	DIALOG,
	NAME,
	END
};

enum class StageType
{
	Battle,
	Rest,
	MiniBoss,
	Boss
};

enum class CycleType
{
	Normal,
	Final
};
