#include "pch.h"
#include "Core.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
void Core::MainUpdate()
{
	Time::Update();
	Input::Update();
	// 게임 로직
	GET_SINGLE(SceneManager)->Update();
	// 물리: 쌓인 시간만큼 1/60초씩(흔한 물리들이 기본값 60)
	m_physicsAccum += fDT;                            
	while (m_physicsAccum >= FIXED_DT)
	{
		// 힘 -> 속도 -> 위치 (이걸 적분한다고 한다)
		GET_SINGLE(SceneManager)->FixedUpdate(FIXED_DT);   
		// 겹침 -> 밀어내기(Resolve) -> Enter/Stay/Exit
		GET_SINGLE(CollisionManager)->Update();            
		m_physicsAccum -= FIXED_DT;
	}
	// 지연이벤트 처리
	GET_SINGLE(SceneManager)->Flush();
	// 위에서 요청한 Sound요청 밑에서 받아주기
	GET_SINGLE(SoundManager)->Update();
}
bool Core::Init(HWND hWnd)
{
	//float f;
	//int* a = (int*)&f;

	// 각종 매니저라던가
	// 세팅값
	// input
	// delta time
	m_hWnd = hWnd;
	m_hDC = ::GetDC(m_hWnd);
	::SetStretchBltMode(m_hDC, COLORONCOLOR);

	srand(static_cast<unsigned int>(time(nullptr)));

	Time::Init();
	GET_SINGLE(ResourceManager)->Init();
	// 사운드 경로가 ResourceManager의 리소스 경로를 쓰므로 그 다음에 초기화
	GET_SINGLE(SoundManager)->Init();
	GET_SINGLE(SceneManager)->Init();
	CreateBackBuffer();
	return true;
}
void Core::CleanUp()
{
	//m_gameScene.Release();
	GET_SINGLE(SceneManager)->Release();
	GET_SINGLE(SoundManager)->Release();
	GET_SINGLE(ResourceManager)->Release();
	ReleaseBackBuffer();
	::ReleaseDC(m_hSubWnd, m_hSubDC);
	::ReleaseDC(m_hWnd, m_hDC);
}


void Core::ReleaseBackBuffer()
{
	::DeleteDC(m_hAlphaDC);
	::DeleteObject(m_hAlphaBit);

	::DeleteDC(m_hTempDC);
	::DeleteObject(m_hTempBit);

	::DeleteDC(m_hBackDC);
	::DeleteObject(m_hBackBit);

	::DeleteDC(m_hHighBackDC);
	::DeleteObject(m_hHighBackBit);
}
void Core::CreateBackBuffer()
{
	m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hBackDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hBackDC, m_hBackBit);

	m_hHighBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE);
	m_hHighBackDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hHighBackDC, m_hHighBackBit);

	m_hTempBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hTempDC = ::CreateCompatibleDC(m_hDC);
	m_hOldTempBit = (HBITMAP)::SelectObject(m_hTempDC, m_hTempBit);

	m_hAlphaBit = ::CreateCompatibleBitmap(m_hDC, 1, 1);
	m_hAlphaDC = ::CreateCompatibleDC(m_hDC);
	m_hOldAlphaBit = (HBITMAP)::SelectObject(m_hAlphaDC, m_hAlphaBit);


	//// 멀티 윈도우 버전
	//m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT);
	//m_hBackDC = ::CreateCompatibleDC(m_hDC);
	//::SelectObject(m_hBackDC, m_hBackBit);
	//::SetViewportOrgEx(m_hBackDC, MAIN_OFFSET, 0, nullptr);
}

void Core::MainRender()
{
	//::SetWindowPos();
	//::MoveWindow();
	Scene* curScene = GET_SINGLE(SceneManager)->GetCurScene();
	if (curScene != nullptr && curScene->IsHighResolution())
	{
		MainRenderHighResolution();
		return;
	}
	::PatBlt(m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITENESS); // 값 채울때
	GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	::StretchBlt(m_hDC, 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE,
				m_hBackDC, 0, 0, WINDOW_WIDTH,WINDOW_HEIGHT, SRCCOPY);
	
	//::PatBlt(m_hBackDC, -MAIN_OFFSET, 0, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT, WHITENESS); // 값 채울때
	//GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	//::BitBlt(m_hSubDC , 0, 0, SUB_WIDTH, WINDOW_HEIGHT, m_hBackDC, -MAIN_OFFSET, 0, SRCCOPY);

	//::Patblt(); // 색칠할때
	//::Bitblt(); // 그냥 옮길때
	//::TransparentBlt(); // 색 뺄떄 + 누끼
	//::StretchBlt(); // 확대 축소, 반전(flip)
	//::PlgBlt(); // 회전 + 마스크
	//::AlphaBlend(); // 알파값 조절할때
}






void Core::MainRenderHighResolution()
{
	// 논리 좌표(WINDOW_WIDTH x WINDOW_HEIGHT)를 창 크기로 매핑해서 그대로 그림
	::SetMapMode(m_hHighBackDC, MM_ANISOTROPIC);
	::SetWindowExtEx(m_hHighBackDC, WINDOW_WIDTH, WINDOW_HEIGHT, nullptr);
	::SetViewportExtEx(m_hHighBackDC, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE, nullptr);

	::PatBlt(m_hHighBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITENESS);
	GET_SINGLE(SceneManager)->Render(m_hHighBackDC);

	// 복사할 때는 매핑 없이 픽셀 그대로
	::SetMapMode(m_hHighBackDC, MM_TEXT);
	::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE,
		m_hHighBackDC, 0, 0, SRCCOPY);
}

void Core::GameLoop()
{
	MainUpdate();
	//
	MainRender();	
}



