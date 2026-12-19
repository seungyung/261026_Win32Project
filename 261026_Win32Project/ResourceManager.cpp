#include "ResourceManager.h"

bool ResourceManager::Init()
{
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	if(!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	RegisterBrushes();
	RegisterPens();
	RegisterFonts();
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Red] = ::CreateSolidBrush(RGB(255, 40, 40));
	m_brushes[(int)BrushType::DarkRed] = ::CreateSolidBrush(RGB(120, 0, 0));
	m_brushes[(int)BrushType::Yellow] = ::CreateSolidBrush(RGB(255, 255, 0));
	m_brushes[(int)BrushType::Green] = ::CreateSolidBrush(RGB(40, 200, 80));
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::White] = ::CreateSolidBrush(RGB(255, 255, 255));
	m_brushes[(int)BrushType::Gray] = ::CreateSolidBrush(RGB(120, 120, 120));
	m_brushes[(int)BrushType::Black] = ::CreateSolidBrush(RGB(0, 0, 0));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 40, 40));
	m_pens[(int)PenType::DarkRed] = ::CreatePen(PS_SOLID, 1, RGB(120, 0, 0));
	m_pens[(int)PenType::Orange2] = ::CreatePen(PS_SOLID, 2, RGB(255, 100, 0));
	m_pens[(int)PenType::Yellow1] = ::CreatePen(PS_SOLID, 1, RGB(255, 255, 0));
	m_pens[(int)PenType::Yellow2] = ::CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(40, 200, 80));
	m_pens[(int)PenType::White1] = ::CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	m_pens[(int)PenType::White2] = ::CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
	m_pens[(int)PenType::White3] = ::CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
	m_pens[(int)PenType::Gray] = ::CreatePen(PS_SOLID, 1, RGB(120, 120, 120));
	m_pens[(int)PenType::Black] = ::CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
}

void ResourceManager::RegisterFonts()
{
	//HFONT CreateFontW(
	//	int     cHeight,          // 1  높이
	//	int     cWidth,           // 2  폭
	//	int     cEscapement,      // 3  글줄 기울기 각도
	//	int     cOrientation,     // 4  글자 하나하나의 각도
	//	int     cWeight,          // 5  굵기
	//	DWORD   bItalic,          // 6  기울임
	//	DWORD   bUnderline,       // 7  밑줄
	//	DWORD   bStrikeOut,       // 8  취소선
	//	DWORD   iCharSet,         // 9  문자 집합
	//	DWORD   iOutPrecision,    // 10 출력 정밀도
	//	DWORD   iClipPrecision,   // 11 클리핑 정밀도
	//	DWORD   iQuality,         // 12 렌더링 품질
	//	DWORD   iPitchAndFamily,  // 13 고정폭 여부, 계열
	//	LPCWSTR pszFaceName       // 14 폰트 이름
	//);
	
	fs::path fontPath = m_resPath / L"Font";

	::AddFontResourceExW(
		(fontPath / L"Gyeolui16.ttf").c_str(),
		FR_PRIVATE, nullptr);

	::AddFontResourceExW(
		(fontPath / L"GyeoluiChe16.ttf").c_str(),
		FR_PRIVATE, nullptr);

	::AddFontResourceExW(
		(fontPath / L"Undertalenamekr.ttf").c_str(),
		FR_PRIVATE, nullptr);

	
	m_fonts[(int)FontType::DIALOG] = ::CreateFontW(
	-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
	DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
	NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"GyeoluiChe16");
	
	m_fonts[(int)FontType::SUBTITLE] = ::CreateFontW(
	-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
	DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
	NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"Gyeolui16");
	
	m_fonts[(int)FontType::NAME] = ::CreateFontW(
	-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
	DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
	NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"Undertalenamekr");
}

void ResourceManager::Release()
{
	for (int i = 0; i < (int)PenType::END; ++i)
		::DeleteObject(m_pens[i]);
	for (int i = 1; i < (int)BrushType::END; ++i)
		::DeleteObject(m_brushes[i]);
	for (int i = 0; i < (int)FontType::END; ++i)
		::DeleteObject(m_fonts[i]);

	m_textures.clear();
}

Texture* ResourceManager::GetTexture(const wstring& key) const
{
	auto iter = m_textures.find(key);
	if (iter == m_textures.end())
		return nullptr;
	return iter->second.get();
}

void ResourceManager::RegisterTextures()
{
	//Player
	LoadTexture(L"Heart", L"Texture\\heart.bmp");
	LoadTexture(L"Heart_Purple", L"Texture\\heart_purple.bmp");
	LoadTexture(L"Heart_Yellow", L"Texture\\heart_yellow.bmp");
	LoadTexture(L"Heart_Orange", L"Texture\\heart_orange.bmp");

	LoadTexture(L"Mirror_Enemy", L"Texture\\mirror_enemy.bmp");
	LoadTexture(L"Mirror_Enemy_Broken", L"Texture\\mirror_enemy_broken.bmp");
	LoadTexture(L"Clock_Keeper", L"Texture\\clock_keeper.bmp");
	LoadTexture(L"Clock_Keeper_Frozen", L"Texture\\clock_keeper_frozen.bmp");
	LoadTexture(L"Clock_Keeper_Mad", L"Texture\\clock_keeper_mad.bmp");
	LoadTexture(L"Clock_Keeper_Mad_Frozen", L"Texture\\clock_keeper_mad_frozen.bmp");
	LoadTexture(L"Lancer", L"Texture\\lancer.bmp");
	LoadTexture(L"Lancer_Enraged", L"Texture\\lancer_enraged.bmp");

	//Bullet
	LoadTexture(L"Bullet_Pellet", L"Texture\\Bullet\\bullet_pellet.bmp");
	LoadTexture(L"Bullet_Triangle", L"Texture\\Bullet\\bullet_triangle.bmp");
	LoadTexture(L"Bullet_Star", L"Texture\\Bullet\\bullet_star.bmp");
	LoadTexture(L"Bullet_Star_Yellow", L"Texture\\Bullet\\bullet_star_yellow.bmp");
	LoadTexture(L"Bullet_Spear", L"Texture\\Bullet\\bullet_spear.bmp");
	LoadTexture(L"Bullet_Spear_Yellow", L"Texture\\Bullet\\bullet_spear_yellow.bmp");
	LoadTexture(L"Bullet_Ring", L"Texture\\Bullet\\bullet_ring.bmp");
	
	//UI
	LoadTexture(L"CampfireSheet", L"Texture\\campfire_24_sheet.bmp");

}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

