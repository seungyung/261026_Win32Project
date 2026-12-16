#pragma once
#include "Scene.h"
#include "StageUI.h"

class RestScene : public Scene
{
private:
	enum class RestState
	{
		Ready,      // 휴식 여부 선택
		Rested      // 선택 결과 확인
	};

	// 선택지 정보
	static constexpr int OPTION_COUNT = 2;

	wstring OPTION_NAMES[OPTION_COUNT] =
	{
		L"휴식한다",
		L"떠난다"
	};

	// 대사
	vector<wstring> READY_LINES =
	{
		L"* 모닥불의 온기가 몸을 감싼다.",
		L"* 결의가 차오른다."
	};

	vector<wstring> REST_LINES =
	{
		L"* 불가에 앉아 잠시 눈을 붙였다.",
		L"* HP가 모두 회복되었다."
	};

	vector<wstring> LEAVE_LINES =
	{
		L"* 불씨를 뒤로하고 길을 나선다."
	};

public:
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	void HandleInput();
	void HandleReadyInput();
	void HandleRestedInput();

	void DrawFooter(HDC hdc) const;

private:
	RestState m_state = RestState::Ready;
	int m_selectedIndex = 0;

	DialogTyper m_typer;
	std::unique_ptr<Object> m_campfire;
};