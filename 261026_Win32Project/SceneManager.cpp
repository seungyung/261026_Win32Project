#include "pch.h"
#include "SceneManager.h"
#include "BattleScene.h"
#include "TitleScene.h"
#include "RestScene.h"
#include "CollisionManager.h"
#include "MapManager.h"
void SceneManager::Init()
{
	RegisterScene<BattleScene>(L"Battle");
	RegisterScene<TitleScene>(L"Title");
	RegisterScene<RestScene>(L"Rest");

	LoadScene(L"Title");
}

void SceneManager::LoadScene(const wstring& sceneName)
{
	auto iter = m_scenes.find(sceneName);
	if (iter == m_scenes.end())
		return;

	ChangeSceneWithFade(iter->second.get());
}

void SceneManager::ChangeSceneWithFade(Scene* targetScene)
{
	// 첫 씬은 바로 넣고 페이드 인만 한다
	if (m_curScene == nullptr)
	{
		m_nextScene = targetScene;
		m_isTransitioning = true;
		m_isFadeOut = false;
		m_fadeEffect.StartFadeIn();
		return;
	}

	// 이미 어두워지는 중이면 목적지만 바꾼다
	if (m_isFadeOut)
	{
		m_pendingScene = targetScene;
		return;
	}

	m_pendingScene = targetScene;
	m_isTransitioning = true;
	m_isFadeOut = true;
	m_fadeEffect.StartFadeOut();
}

void SceneManager::UpdateFade(float deltaTime)
{
	m_fadeEffect.Update(deltaTime);

	if (!m_isTransitioning)
		return;

	if (!m_fadeEffect.IsFinished())
		return;

	// 화면이 완전히 어두워졌으면 씬을 예약하고 페이드 인 시작
	// 실제 교체는 Flush에서 일어난다
	if (m_isFadeOut)
	{
		m_isFadeOut = false;
		m_nextScene = m_pendingScene;
		m_pendingScene = nullptr;
		m_fadeEffect.StartFadeIn();
		return;
	}

	m_isTransitioning = false;
}

void SceneManager::RenderFade(HDC hdc, int width, int height)
{
	m_fadeEffect.Render(hdc, width, height);
}

void SceneManager::Release()
{
	//for (auto& [name, scene] : m_scenes)
	//{
	//	SAFE_DELETE(scene);
	//}
	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();
	m_scenes.clear();
	m_curScene = nullptr;
}

void SceneManager::Update()
{
	// 히트스톱/타임스케일에 영향받지 않게 unscaled 시간 사용
	UpdateFade(Time::GetUnscaledDT());

	// 어두워지는 동안에는 이전 씬을 멈춰둔다
	if (m_isFadeOut)
		return;

	if (m_curScene != nullptr && m_nextScene == nullptr && !m_isTransitioning && GET_KEYDOWN(Key::E))
	{
		if (m_curScene == m_scenes.at(L"Title").get())
			GET_SINGLE(MapManager)->StartRun();
		else
			GET_SINGLE(MapManager)->CompleteStage();

		return;
	}

	if (m_curScene != nullptr)
		m_curScene->Update();
	//// 예약된 씬이 있으면
	//if (m_nextScene != nullptr)
	//{
	//	GET_SINGLE(CollisionManager)->Clear();
	//	// 현재 씬 있으면
	//	if (m_curScene != nullptr)
	//		m_curScene->Release();

	//	m_curScene = m_nextScene;
	//	m_nextScene = nullptr;
	//	m_curScene->Init();
	//}
	//if (m_curScene != nullptr)
	//	m_curScene->Update();

}

void SceneManager::Render(HDC hdc)
{
	//int* ptr = new int;
	if (m_curScene != nullptr)
		m_curScene->Render(hdc);

	RenderFade(hdc, WINDOW_WIDTH, WINDOW_HEIGHT);
}


void SceneManager::RemoveDeadObjects()
{
	if (m_curScene != nullptr)
		m_curScene->RemoveDeadObjects();
}

void SceneManager::Flush()
{
	if (m_curScene != nullptr)
		m_curScene->Flush();
	if (m_nextScene == nullptr)
		return;

	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();

	m_curScene = m_nextScene;
	m_nextScene = nullptr;
	Time::Reset();


	m_curScene->Init();
	m_curScene->Flush();
}

void SceneManager::FixedUpdate(float dt)
{
	if (m_isFadeOut)
		return;

	if (m_curScene != nullptr)
		m_curScene->FixedUpdate(dt);
}
