#pragma once
#define SAFE_DELETE(ptr) if(ptr !=nullptr) {delete ptr; ptr= nullptr;}
#define GET_SINGLE(className) className::GetInst()
#define DECLARE_SINGLE(className)					\
private:											\
	className()=default;							\
public:												\
	className(const className&) = delete;			\
	className& operator=(const className&) = delete;\
public:												\
	static className* GetInst()						\
	{												\
		static className inst;						\
		return &inst;								\
	}

#define fDT Time::GetDT()
#define GET_KEY(key) Input::GetKey(key)
#define GET_KEYDOWN(key) Input::GetKeyDown(key)
#define GET_KEYUP(key) Input::GetKeyUp(key)

inline const wchar_t* TITLE_NAME = L"2-1 framework";
constexpr int SUB_WIDTH = 300;
constexpr int SUB_GAP = 100;
constexpr int MAIN_OFFSET = SUB_WIDTH + SUB_GAP;

//constexpr int WINDOW_WIDTH = 1280;
//constexpr int WINDOW_HEIGHT = 720;

constexpr int TILE = 32;
constexpr int WINDOW_WIDTH = TILE * 20; 
constexpr int WINDOW_HEIGHT = WINDOW_WIDTH * 9 / 16;
constexpr int SCALE = 2;
constexpr float FIXED_DT = 1.f / 60.f;

//»ö ÁöÁ¤
namespace Colors
{
	constexpr COLORREF White = RGB(255, 255, 255);
	constexpr COLORREF Black = RGB(0, 0, 0);
	constexpr COLORREF Gray = RGB(120, 120, 120);
	constexpr COLORREF Red = RGB(255, 40, 40);
	constexpr COLORREF Orange = RGB(255, 100, 0);
	constexpr COLORREF Yellow = RGB(255, 255, 0);
}