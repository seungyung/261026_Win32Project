#pragma once

class TimeStop
{
public:
	static bool IsStopped() { return s_stopped; }
	static void Set(bool stopped) { s_stopped = stopped; }
private:
	inline static bool s_stopped = false;
};
