#pragma once
#include "Enums.h"
#include "GDISelector.h"

// 인라인 함수로 Utils 집합
class Texture;
namespace Utils
{
	inline RECT MakeRect(Vec2 pos, Vec2 size)
	{
		return RECT
		{
			(LONG)(pos.x - size.x / 2),
			(LONG)(pos.y - size.y / 2),
			(LONG)(pos.x + size.x / 2),
			(LONG)(pos.y + size.y / 2)
		};		
	}
	// 사각형
	inline void DrawRect(HDC hdc, Vec2 pos, Vec2 size)
	{
		RECT rt = MakeRect(pos, size);
		::Rectangle(hdc, rt.left, rt.top, rt.right, rt.bottom);
	}
	// 타원
	inline void DrawEllipse(HDC hdc, Vec2 pos, Vec2 size)
	{
		RECT rt = MakeRect(pos, size);
		::Ellipse(hdc, rt.left, rt.top, rt.right, rt.bottom);
	}
	// 선
	inline void DrawLine(HDC hdc, Vec2 from, Vec2 to)
	{
		::MoveToEx(hdc, (int)from.x, (int)from.y, nullptr);
		::LineTo(hdc, (int)to.x, (int)to.y);
	}
	// 글자 - 위치
	inline void DrawTextColor(HDC hdc, Vec2 pos, const wstring& text,
								COLORREF color = RGB(0,0,0))
	{
		::SetBkMode(hdc, TRANSPARENT); // 투명 고정
		::SetTextColor(hdc, color);
		::TextOut(hdc, (int)pos.x, (int)pos.y, text.c_str(), text.length());
	}
	// 글자 - 박스에다가 
	inline void DrawTextColorBox(HDC hdc, Vec2 pos, Vec2 size, 
		const wstring& text, COLORREF color = RGB(0, 0, 0),
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE)
	{
		RECT rt = MakeRect(pos, size);
		::SetBkMode(hdc, TRANSPARENT); // 투명 고정
		::SetTextColor(hdc, color);		
		::DrawText(hdc, text.c_str(), text.length(), &rt, format);
	}
	// 글자 - 크기 / 굵기 지정
	inline void DrawTextFont(HDC hdc, Vec2 pos, Vec2 size,
		const wstring& text, COLORREF color,
		int fontHeight, int weight = FW_NORMAL,
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE)
	{
		HFONT hFont = ::CreateFontW(-fontHeight, 0, 0, 0, weight, FALSE, FALSE, FALSE,
			DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"DungGeunMo");
		HFONT hOldFont = (HFONT)::SelectObject(hdc, hFont);
		RECT rt = MakeRect(pos, size);
		::SetBkMode(hdc, TRANSPARENT);
		::SetTextColor(hdc, color);
		::DrawText(hdc, text.c_str(), (int)text.length(), &rt, format);
		::SelectObject(hdc, hOldFont);
		::DeleteObject(hFont);
	}
	
	// 등록된 폰트 사용
	inline void DrawTextFont(HDC hdc, Vec2 pos, Vec2 size,
		const wstring& text, COLORREF color, FontType fontType,
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE)
	{
		GDISelector font(hdc, fontType);

		RECT rt = MakeRect(pos, size);

		::SetBkMode(hdc, TRANSPARENT);
		::SetTextColor(hdc, color);
		::DrawText(hdc, text.c_str(), (int)text.length(), &rt, format);
	}
	
	// 글자 - 외곽선 포함
	inline void DrawTextOutline(HDC hdc, Vec2 pos, Vec2 size,
		const wstring& text, COLORREF color, COLORREF outlineColor,
		int fontHeight, int weight = FW_BOLD,
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE)
	{
		HFONT hFont = ::CreateFontW(-fontHeight, 0, 0, 0, weight, FALSE, FALSE, FALSE,
			DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"DungGeunMo");
		HFONT hOldFont = (HFONT)::SelectObject(hdc, hFont);
		::SetBkMode(hdc, TRANSPARENT);

		RECT base = MakeRect(pos, size);
		::SetTextColor(hdc, outlineColor);
		for (int dy = -1; dy <= 1; ++dy)
		{
			for (int dx = -1; dx <= 1; ++dx)
			{
				if (dx == 0 && dy == 0)
					continue;
				RECT rt = { base.left + dx, base.top + dy, base.right + dx, base.bottom + dy };
				::DrawText(hdc, text.c_str(), (int)text.length(), &rt, format);
			}
		}
		::SetTextColor(hdc, color);
		::DrawText(hdc, text.c_str(), (int)text.length(), &base, format);

		::SelectObject(hdc, hOldFont);
		::DeleteObject(hFont);
	}
	// todo
	void DrawTexture(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size);
	void DrawTextureRotated(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, float deg);
	void DrawAlpha(HDC hdc, Vec2 pos, Vec2 size, COLORREF color, BYTE alpha);
	void DrawTextureAlpha(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, BYTE alpha);
}