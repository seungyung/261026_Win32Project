#include "MirrorPatterns.h"
#include "KSY/Enemy/BossMotions.h"

using std::move;
using std::erase_if;

MirrorRainPattern::MirrorRainPattern(float interval, bool sideways)
	: m_interval(interval)
	, m_sideways(sideways)
{
}

void MirrorRainPattern::OnStart()
{
	m_timer = 0.f;
	m_count = 0;
}

void MirrorRainPattern::OnUpdate()
{
	if (!Every(m_interval, m_timer))
		return;
	if (m_sideways && m_count % 2 == 1)
		DropSideways();
	else
		DropVertical();
	++m_count;
}

void MirrorRainPattern::DropVertical()
{
	RECT box = BoxRect();
	Vec2 center = BoxCenter();
	float x = RandomRange(box.left + EDGE, box.right - EDGE);
	FireIfClear({ x, box.top + EDGE }, { 0.f, 1.f });
	FireIfClear({ center.x * 2.f - x, box.bottom - EDGE }, { 0.f, -1.f });
}

void MirrorRainPattern::DropSideways()
{
	RECT box = BoxRect();
	Vec2 center = BoxCenter();
	float y = RandomRange(box.top + EDGE, box.bottom - EDGE);
	FireIfClear({ box.left + EDGE, y }, { 1.f, 0.f });
	FireIfClear({ box.right - EDGE, center.y * 2.f - y }, { -1.f, 0.f });
}

void MirrorRainPattern::FireIfClear(Vec2 pos, Vec2 dir)
{
	if (Vec2::Distance(pos, PlayerPos()) < SAFE_DISTANCE)
		return;
	Fire(pos, dir);
}

ReflectionPattern::ReflectionPattern(vector<MirrorAxis> axes, float fireInterval, float pelletSpeed, int fanCount)
	: m_axes(move(axes))
	, m_fireInterval(fireInterval)
	, m_pelletSpeed(pelletSpeed)
	, m_fanCount(fanCount)
{
	for (const MirrorAxis& axis : m_axes)
	{
		if (axis.x)
			m_startOffset.x = -START_X;
		if (axis.y)
			m_startOffset.y = START_Y;
	}
}

Vec2 ReflectionPattern::Reflect(Vec2 pos, MirrorAxis axis) const
{
	return MirrorMotion::Reflect(pos, BoxCenter(), axis.x, axis.y);
}

void ReflectionPattern::OnStart()
{
	m_timer = 0.f;
	m_next = 0;
	for (int i = 0; i < (int)m_axes.size(); ++i)
		Fire(Reflect(PlayerPos(), m_axes[i]), {}, i + 1);
}

void ReflectionPattern::OnUpdate()
{
	if (m_axes.empty() || !Every(m_fireInterval, m_timer))
		return;
	Vec2 from = Reflect(PlayerPos(), m_axes[m_next]);
	m_next = (m_next + 1) % (int)m_axes.size();
	Vec2 toPlayer = PlayerPos() - from;
	if (toPlayer.LengthSquared() <= 0.f)
		return;
	FireFan(from, toPlayer, m_fanCount, FAN_SPREAD, m_pelletSpeed);
}

KaleidoFanPattern::KaleidoFanPattern(int count, float spreadDeg, float speed, float interval)
	: m_count(count)
	, m_spreadDeg(spreadDeg)
	, m_speed(speed)
	, m_interval(interval)
{
	m_startOffset = { 0.f, START_Y };
}

void KaleidoFanPattern::OnStart()
{
	m_timer = 0.f;
	m_volley = 0;
}

void KaleidoFanPattern::OnUpdate()
{
	if (!Every(m_interval, m_timer))
		return;
	Vec2 top = EnemyPos();
	Vec2 bottom = { top.x, BoxCenter().y * 2.f - top.y };
	float twist = (m_volley % 2 == 0) ? 0.f : m_spreadDeg / (m_count * 2.f);
	Vec2 aimTop = (PlayerPos() - top).Rotated(DegToRad(twist));
	Vec2 aimBottom = (PlayerPos() - bottom).Rotated(DegToRad(-twist));
	FireFan(top, aimTop, m_count, m_spreadDeg, m_speed);
	FireFan(bottom, aimBottom, m_count, m_spreadDeg, m_speed);
	++m_volley;
}

ShatterPattern::ShatterPattern(float seedInterval, float fuse, int shardCount, float shardSpeed)
	: m_seedInterval(seedInterval)
	, m_fuse(fuse)
	, m_shardCount(shardCount)
	, m_shardSpeed(shardSpeed)
{
}

void ShatterPattern::OnStart()
{
	m_timer = m_seedInterval;
	m_seeds.clear();
}

void ShatterPattern::OnUpdate()
{
	UpdateSeeds();
	if (Every(m_seedInterval, m_timer))
		PlantSeed();
}

void ShatterPattern::PlantSeed()
{
	Vec2 pos = RandomInBoxAwayFromPlayer(BOX_MARGIN, SAFE_DISTANCE);
	Fire(pos, {}, SEED_SLOT);
	m_seeds.push_back({ pos, m_fuse });
}

void ShatterPattern::UpdateSeeds()
{
	for (PendingSeed& seed : m_seeds)
	{
		seed.remain -= fDT;
		if (seed.remain <= 0.f)
			FireRing(seed.pos, m_shardCount, m_shardSpeed, RandomRange(0.f, 360.f), SHARD_SLOT);
	}
	erase_if(m_seeds, [](const PendingSeed& seed) { return seed.remain <= 0.f; });
}
