#include "pch.h"
#include "StageUI.h"
#include "ResourceManager.h"
#include "Texture.h"

// ---------------- DialogTyper ----------------

void DialogTyper::Start(const vector<wstring>& lines)
{
	m_lines = lines;
	m_totalCount = 0;
	for (const wstring& line : m_lines)
		m_totalCount += (int)line.length();

	m_visibleCount = 0;
	m_timer = 0.f;
	m_blinkTimer = 0.f;
}

void DialogTyper::Update(float dt)
{
	if (IsDone())
	{
		// 다 출력하면 계속 표시를 깜빡임
		m_blinkTimer += dt;
		if (m_blinkTimer >= BLINK_INTERVAL * 2)
			m_blinkTimer -= BLINK_INTERVAL * 2;
		return;
	}

	m_timer += dt;
	while (m_timer >= CHAR_INTERVAL && !IsDone())
	{
		m_timer -= CHAR_INTERVAL;
		++m_visibleCount;
	}
}

void DialogTyper::Skip()
{
	m_visibleCount = m_totalCount;
	m_blinkTimer = 0.f;
}

wstring DialogTyper::GetVisibleLine(int index) const
{
	// 앞줄에서 쓰고 남은 글자 수만큼만 보여줌
	int remain = m_visibleCount;
	for (int i = 0; i < index; ++i)
		remain -= (int)m_lines[i].length();

	if (remain <= 0)
		return L"";

	const wstring& line = m_lines[index];
	if (remain >= (int)line.length())
		return line;
	return line.substr(0, remain);
}

// ---------------- 기본 도형 ----------------

void StageUI::FillBox(HDC hdc, float x, float y, float w, float h, COLORREF color)
{
	HBRUSH hBrush = ::CreateSolidBrush(color);
	RECT rt = { (LONG)x, (LONG)y, (LONG)(x + w), (LONG)(y + h) };
	::FillRect(hdc, &rt, hBrush);
	::DeleteObject(hBrush);
}

void StageUI::DrawFrame(HDC hdc, float x, float y, float w, float h, float thickness, COLORREF color)
{
	// 바깥을 테두리색으로 채우고 안쪽을 검은색으로 덮음
	FillBox(hdc, x, y, w, h, color);
	FillBox(hdc, x + thickness, y + thickness, w - thickness * 2, h - thickness * 2, COLOR_BLACK);
}

void StageUI::DrawString(HDC hdc, float x, float y, float w, float h, const wstring& text,
	int fontHeight, COLORREF color, UINT format)
{
	Vec2 center = { x + w / 2, y + h / 2 };
	Utils::DrawTextFont(hdc, center, { w, h }, text, color, fontHeight, FW_NORMAL, format);
}

// ---------------- 화면 구성 ----------------

void StageUI::DrawBackground(HDC hdc)
{
	FillBox(hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, COLOR_BLACK);
}

void StageUI::DrawRoomName(HDC hdc, const wstring& name)
{
	DrawString(hdc, 16, 6, 200, 14, name, FONT_SMALL, COLOR_GRAY);
}

void StageUI::DrawDialog(HDC hdc, const DialogTyper& typer)
{
	DrawFrame(hdc, DIALOG_X, DIALOG_Y, DIALOG_W, DIALOG_H, DIALOG_BORDER, COLOR_WHITE);

	float textW = DIALOG_W - (DIALOG_TEXT_X - DIALOG_X) * 2;
	for (int i = 0; i < typer.GetLineCount(); ++i)
	{
		float y = DIALOG_TEXT_Y + i * DIALOG_LINE_GAP;
		DrawString(hdc, DIALOG_TEXT_X, y, textW, LINE_HEIGHT, typer.GetVisibleLine(i), FONT_LARGE, COLOR_WHITE);
	}
}

void StageUI::DrawChoices(HDC hdc, const wstring* names, int count, int selectedIndex)
{
	for (int i = 0; i < count; ++i)
	{
		float x = CHOICE_X + i * CHOICE_GAP;

		// 선택된 항목은 노란 글자 + 왼쪽에 하트
		COLORREF color = COLOR_WHITE;
		if (i == selectedIndex)
		{
			color = COLOR_YELLOW;
			DrawHeart(hdc, x + HEART_OFFSET_X, CHOICE_Y + (LINE_HEIGHT - HEART_H) / 2);
		}

		DrawString(hdc, x, CHOICE_Y, 200, LINE_HEIGHT, names[i], FONT_LARGE, color);
	}
}

void StageUI::DrawContinueMark(HDC hdc, const DialogTyper& typer)
{
	if (!typer.IsDone() || !typer.IsBlinkOn())
		return;

	FillBox(hdc, DIALOG_X + DIALOG_W - 20, DIALOG_Y + DIALOG_H - 20, 6, 6, COLOR_WHITE);
}

void StageUI::DrawStatusBar(HDC hdc, int hp, int maxHp)
{
	DrawString(hdc, 24, STATUS_Y, 100, LINE_HEIGHT, L"PLAYER", FONT_LARGE, COLOR_WHITE);
	DrawString(hdc, 130, STATUS_Y, 80, LINE_HEIGHT, L"LV 1", FONT_LARGE, COLOR_WHITE);
	DrawString(hdc, HP_BAR_X - 24, STATUS_Y, 20, LINE_HEIGHT, L"HP", FONT_SMALL, COLOR_WHITE);

	// 최대 체력만큼 빨간 막대, 현재 체력만큼 노란 막대
	float barY = STATUS_Y + (LINE_HEIGHT - HP_BAR_H) / 2;
	float maxW = maxHp * HP_BAR_UNIT;
	FillBox(hdc, HP_BAR_X, barY, maxW, HP_BAR_H, COLOR_DARK_RED);
	FillBox(hdc, HP_BAR_X, barY, hp * HP_BAR_UNIT, HP_BAR_H, COLOR_YELLOW);

	wstring hpText = std::format(L"{} / {}", hp, maxHp);
	DrawString(hdc, HP_BAR_X + maxW + 12, STATUS_Y, 120, LINE_HEIGHT, hpText, FONT_LARGE, COLOR_WHITE);
}

void StageUI::DrawGuide(HDC hdc, const wstring& text)
{
	DrawString(hdc, 24, WINDOW_HEIGHT - 20, WINDOW_WIDTH - 48, 16, text, FONT_SMALL, COLOR_GRAY);
}

// ---------------- 그림 ----------------

void StageUI::DrawImage(HDC hdc, const wstring& key, float x, float y)
{
	// 이름표로 찾아서 원본 크기로 그림 (x, y: 왼쪽 위)
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(key);
	if (tex == nullptr)
		return;

	// 왼쪽 위 기준 → 가운데 기준으로 바꿔서 넘김
	Vec2 size = { (float)tex->GetWidth(), (float)tex->GetHeight() };
	Vec2 center = { x + size.x / 2, y + size.y / 2 };
	Utils::DrawTexture(hdc, tex, center, size);
}

void StageUI::DrawHeart(HDC hdc, float x, float y)
{
	DrawImage(hdc, L"Heart", x, y);
}

void StageUI::DrawSheetFrame(HDC hdc, const wstring& key, Vec2 origin, int frame, int count, int scale)
{
	Texture* sheet = GET_SINGLE(ResourceManager)->GetTexture(key);
	if (sheet == nullptr)
		return;

	const int width = sheet->GetWidth() / count;
	const int height = sheet->GetHeight();
	::TransparentBlt(hdc, (int)origin.x, (int)origin.y,
		width * scale, height * scale,
		sheet->GetTextureDC(), frame * width, 0, width, height, RGB(255, 0, 255));
}

void StageUI::DrawChest(HDC hdc, Vec2 pos, bool isOpen, float elapsed)
{
	// 0~5: 잠금 상태의 반짝임, 6~11: 열림, 12~19: 보상 빛 반복
	int frame = std::min(5, (int)(std::fmod(elapsed, 2.4f) * 12.f));
	if (isOpen)
	{
		const int tick = (int)(elapsed * 12.f);
		frame = tick < 6 ? 6 + tick : 12 + (tick - 6) % 8;
	}

	DrawSheetFrame(hdc, L"ChestSheet", { pos.x - CHEST_ANCHOR_X, pos.y - CHEST_ANCHOR_Y }, frame, 20, CHEST_SCALE);
}

void StageUI::DrawCampfire(HDC hdc, Vec2 pos, float elapsed)
{
	const int frame = (int)(elapsed * 16.f) % 16;
	DrawSheetFrame(hdc, L"CampfireSheet", { pos.x - CAMPFIRE_ANCHOR_X, pos.y - CAMPFIRE_ANCHOR_Y }, frame, 16, CAMPFIRE_SCALE);
}

// ---------------- 입력 ----------------

bool StageUI::IsConfirmDown()
{
	return GET_KEYDOWN(Key::ENTER);
}

void StageUI::MoveChoice(int& selectedIndex, int count)
{
	if (GET_KEYDOWN(Key::A))
		selectedIndex = std::max(selectedIndex - 1, 0);
	else if (GET_KEYDOWN(Key::D))
		selectedIndex = std::min(selectedIndex + 1, count - 1);
}
