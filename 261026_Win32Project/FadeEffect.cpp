#include "pch.h"
#include "FadeEffect.h"

void FadeEffect::StartFadeOut()
{
    _state = FadeState::FadeOut;
    _elapsedTime = 0.0f;
    _alpha = 0.0f;
}

void FadeEffect::StartFadeIn()
{
    _state = FadeState::FadeIn;
    _elapsedTime = 0.0f;
    _alpha = 1.0f;
}

void FadeEffect::Update(float deltaTime)
{
    if (_state == FadeState::None)
        return;

    _elapsedTime += deltaTime;

    float t = _elapsedTime / _duration;

    if (t > 1.0f)
        t = 1.0f;

    // SmoothStep
    float smooth = t * t * (3.0f - 2.0f * t);

    if (_state == FadeState::FadeOut)
    {
        _alpha = smooth;
    }
    else if (_state == FadeState::FadeIn)
    {
        _alpha = 1.0f - smooth;
    }

    if (t >= 1.0f)
    {
        _state = FadeState::None;
    }
}

void FadeEffect::Render(HDC hdc, int width, int height)
{
    if (_alpha <= 0.0f || width <= 0 || height <= 0)
        return;

    HDC fadeDC = CreateCompatibleDC(hdc);

    if (!fadeDC)
        return;

    HBITMAP bitmap = CreateCompatibleBitmap(hdc, 1, 1);

    if (!bitmap)
    {
        DeleteDC(fadeDC);
        return;
    }

    HGDIOBJ oldBitmap = SelectObject(fadeDC, bitmap);

    PatBlt(fadeDC, 0, 0, 1, 1, BLACKNESS);

    BLENDFUNCTION blend = {};
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = static_cast<BYTE>(_alpha * 255.0f);
    blend.AlphaFormat = 0;

    AlphaBlend(
        hdc,
        0, 0,
        width, height,
        fadeDC,
        0, 0,
        1, 1,
        blend
    );

    SelectObject(fadeDC, oldBitmap);

    DeleteObject(bitmap);
    DeleteDC(fadeDC);
}

bool FadeEffect::IsFinished() const
{
    return _state == FadeState::None;
}

bool FadeEffect::IsPlaying() const
{
    return _state != FadeState::None;
}
