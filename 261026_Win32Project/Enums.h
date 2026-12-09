#pragma once
enum class Layer
{
	BackGround,
	Default,
	Enemy,
	Player,
	PlayerBullet,
	EnemyBullet,
	Effect,
	END
};

enum class BrushType
{
	Hollow,
	Pink,
	END
};
enum class PenType
{
	Green,
	Red,
	END
};
enum class FontType
{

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