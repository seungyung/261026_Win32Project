#pragma once
// 이징 함수 - t: 0(시작) ~ 1(끝), 범위를 벗어나면 0 ~ 1로 고정
class Ease
{
public:
	static float Clamp01(float t)
	{
		return std::clamp(t, 0.f, 1.f);
	}
	// 천천히 시작해서 빨라짐
	static float InQuad(float t)
	{
		t = Clamp01(t);
		return t * t;
	}
	// 빠르게 시작해서 느려짐
	static float OutQuad(float t)
	{
		t = Clamp01(t);
		return 1.f - (1.f - t) * (1.f - t);
	}
	// 천천히 시작 -> 빨라짐 -> 천천히 끝남
	static float InOutQuad(float t)
	{
		t = Clamp01(t);
		return (t < 0.5f) ? 2.f * t * t : 1.f - 2.f * (1.f - t) * (1.f - t);
	}
};
