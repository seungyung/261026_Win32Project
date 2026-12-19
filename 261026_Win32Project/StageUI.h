#pragma once

class Object;
class Artifact;

class DialogTyper
{
public:
    void Start(const vector<wstring>& lines);
    void Update(float deltaTime);
    void Skip();
    
    bool IsDone() const { return m_visibleCount >= m_totalCount; }
    bool IsBlinking() const { return m_blinkTimer > 0.4f; }
    int GetLineCount() const { return static_cast<int>(m_lines.size()); }
    wstring GetVisibleLine(int index) const;
    
private:
    vector<wstring> m_lines;
    int m_totalCount = 0;
    int m_visibleCount = 0;
    float m_timer = 0.f;
    float m_blinkTimer = 0.f;
};

class StageUI
{
public:
    static void DrawRoomBackground(HDC hdc, const wstring& name);
    static void DrawDialog(HDC hdc, const DialogTyper& typer);
    static void DrawChoices(HDC hdc, const wstring* names, int count, int selectedIndex);
    static void DrawContinueMark(HDC hdc, const DialogTyper& typer);
    static void DrawStatusBar(HDC hdc, int hp, int maxHp);
    static void DrawGuide(HDC hdc, const wstring& text);

    // 애니메이션
    static std::unique_ptr<Object> CreateChest(Vec2 pos);
    static std::unique_ptr<Object> CreateCampfire(Vec2 pos);

    // 입력
    static void MoveChoice(int& selectedIndex, int count);
    
    static void DrawArtifactReward(HDC hdc, const Artifact& artifact, Vec2 pos, Vec2 size);
    
private:
    static void DrawArtifactIcon(HDC hdc, const Artifact& artifact, Vec2 pos, Vec2 size);
};
