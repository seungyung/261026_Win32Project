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
	Hollow,
	END
};
enum class PenType
{
	Red,
	DarkRed,
	Yellow,
	Green,
	White1,
	White2,
	White3,
	Gray,
	END
};
enum class FontType
{
	TITLE,
	SUBTITLE,
	END
};

enum class StageType
{
	Battle,
	Reward,
	Event,
	Rest,
	MiniBoss,
	Boss
};

enum class CycleType
{
	Normal,
	Final
};
