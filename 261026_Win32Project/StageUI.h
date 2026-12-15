#pragma once
// 검은 배경 + 흰 테두리 대화창 + 하트 커서 + 아래쪽 상태줄

// 대화창 글자를 한 글자씩 출력
class DialogTyper
{
public:
	void Start(const vector<wstring>& lines);
	void Update(float dt);
	void Skip();

	bool IsDone() const { return m_visibleCount >= m_totalCount; }
	bool IsBlinkOn() const { return m_blinkTimer < BLINK_INTERVAL; }
	int GetLineCount() const { return (int)m_lines.size(); }
	wstring GetVisibleLine(int index) const;

private:
	static constexpr float CHAR_INTERVAL = 0.035f;   // 한 글자 출력 간격
	static constexpr float BLINK_INTERVAL = 0.4f;    // 계속 표시 깜빡임 간격

	vector<wstring> m_lines;
	int m_totalCount = 0;
	int m_visibleCount = 0;
	float m_timer = 0.f;
	float m_blinkTimer = 0.f;
};

class StageUI
{
public:
	// 색
	static constexpr COLORREF COLOR_BLACK = RGB(0, 0, 0);
	static constexpr COLORREF COLOR_WHITE = RGB(255, 255, 255);
	static constexpr COLORREF COLOR_GRAY = RGB(128, 128, 128);
	static constexpr COLORREF COLOR_YELLOW = RGB(255, 216, 0);
	static constexpr COLORREF COLOR_DARK_RED = RGB(192, 0, 0);

	// 글자 크기 (둥근모꼴은 16px 도트라서 창에서 16px의 배수가 되도록)
	static constexpr int FONT_SMALL = 8;
	static constexpr int FONT_LARGE = 16;

public:
	// 기본 도형 (x, y: 왼쪽 위)
	static void FillBox(HDC hdc, float x, float y, float w, float h, COLORREF color);
	static void DrawFrame(HDC hdc, float x, float y, float w, float h, float thickness, COLORREF color);
	static void DrawString(HDC hdc, float x, float y, float w, float h, const wstring& text,
		int fontHeight, COLORREF color, UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE);

	// 화면 구성
	static void DrawBackground(HDC hdc);
	static void DrawRoomName(HDC hdc, const wstring& name);
	static void DrawDialog(HDC hdc, const DialogTyper& typer);
	static void DrawChoices(HDC hdc, const wstring* names, int count, int selectedIndex);
	static void DrawContinueMark(HDC hdc, const DialogTyper& typer);
	static void DrawStatusBar(HDC hdc, int hp, int maxHp);
	static void DrawGuide(HDC hdc, const wstring& text);

	// 그림 (Resource/Texture의 이미지)
	static void DrawImage(HDC hdc, const wstring& key, float x, float y);
	static void DrawHeart(HDC hdc, float x, float y);
	static void DrawChest(HDC hdc, Vec2 pos, bool isOpen, float elapsed);
	static void DrawCampfire(HDC hdc, Vec2 pos, float elapsed);

	// 입력
	static bool IsConfirmDown();
	static void MoveChoice(int& selectedIndex, int count);



private:
	// 대화창 레이아웃
	static constexpr float DIALOG_X = 24.f;
	static constexpr float DIALOG_Y = 190.f;
	static constexpr float DIALOG_W = 592.f;
	static constexpr float DIALOG_H = 110.f;
	static constexpr float DIALOG_BORDER = 3.f;
	static constexpr float DIALOG_TEXT_X = 44.f;
	static constexpr float DIALOG_TEXT_Y = 200.f;
	static constexpr float DIALOG_LINE_GAP = 24.f;
	static constexpr float LINE_HEIGHT = 20.f;

	// 선택지 레이아웃
	static constexpr float CHOICE_X = 84.f;
	static constexpr float CHOICE_GAP = 256.f;
	static constexpr float CHOICE_Y = 270.f;
	static constexpr float HEART_OFFSET_X = -22.f;

	// 상태줄 레이아웃
	static constexpr float STATUS_Y = 312.f;
	static constexpr float HP_BAR_X = 260.f;
	static constexpr float HP_BAR_UNIT = 2.f;   // 체력 1당 막대 길이
	static constexpr float HP_BAR_H = 12.f;

	// 그림 기준점: pos가 이미지 왼쪽 위에서 얼마나 떨어져 있는지
	static void DrawSheetFrame(HDC hdc, const wstring& key, Vec2 origin, int frame, int count, int scale);
	static constexpr int CHEST_SCALE = 6;
	static constexpr int CAMPFIRE_SCALE = 9;
	static constexpr float HEART_H = 12.f;
	static constexpr float CHEST_ANCHOR_X = 48.f;
	static constexpr float CHEST_ANCHOR_Y = 66.f;
	static constexpr float CAMPFIRE_ANCHOR_X = 72.f;   // 불꽃 가로 중심
	static constexpr float CAMPFIRE_ANCHOR_Y = 117.f;  // 불꽃 아래쪽
};
