#pragma once
//#include "Object.h"
//#include "GameScene.h"
class Core
{
	DECLARE_SINGLE(Core);
public:
	bool Init(HWND hWnd);
	void GameLoop(); 
	void CleanUp();
private:
	void MainUpdate();
	void MainRender();
	void MainRenderHighResolution();
	void CreateBackBuffer();
	void ReleaseBackBuffer();
public:
	HWND GetHwnd() const { return m_hWnd; }
	HDC  GetMainDC() const { return m_hDC; }
	void SetSubHwnd(HWND hWnd)
	{
		m_hSubWnd = hWnd;
		m_hSubDC = ::GetDC(m_hSubWnd);
	}
	HDC GetTempDC() const { return m_hTempDC; }
	HDC GetAlphaDC() const { return m_hAlphaDC; }
private:
	float		m_physicsAccum = 0.f;
	HDC			m_hAlphaDC = nullptr;
	HBITMAP     m_hAlphaBit = nullptr;
	HBITMAP		m_hOldAlphaBit = nullptr;
	HDC     m_hTempDC = nullptr;
	HBITMAP m_hTempBit = nullptr;
	HBITMAP m_hOldTempBit = nullptr;
	// 비트맵
	HBITMAP m_hBackBit;
	HDC		m_hBackDC;
	// 고해상도 씬용 비트맵 (창 크기)
	HBITMAP m_hHighBackBit = nullptr;
	HDC		m_hHighBackDC = nullptr;
	HWND	m_hWnd;
	HDC		m_hDC;
	HWND m_hSubWnd;
	HDC  m_hSubDC;
	//GameScene m_gameScene;
	//Object m_obj;
};
