#pragma once

enum class FadeState
{
    None,
    FadeOut,
    FadeIn
};

class FadeEffect
{
public:
    void StartFadeOut();
    void StartFadeIn();

    void Update(float deltaTime);
    void Render(HDC hdc, int width, int height);

    bool IsFinished() const;
    bool IsPlaying() const;
    
private:
    FadeState _state = FadeState::None;

    float _elapsedTime = 0.0f;
    float _duration = 0.35f;
    float _alpha = 0.0f;
};
