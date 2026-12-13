#include "pch.h"
#include "ResourceManager.h"

bool ResourceManager::Init()
{
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	if(!fs::exists(m_resPath))
		return false;
	RegisterFonts();
	RegisterTextures();
	RegisterBrushes();
	RegisterPens();
	RegisterFonts();
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::White] = ::CreateSolidBrush(RGB(255, 255, 255));
	m_brushes[(int)BrushType::Gray] = ::CreateSolidBrush(RGB(120, 120, 120));
	m_brushes[(int)BrushType::Green] = ::CreateSolidBrush(RGB(40, 200, 80));
	m_brushes[(int)BrushType::DarkRed] = ::CreateSolidBrush(RGB(120, 0, 0));
	m_brushes[(int)BrushType::Yellow] = ::CreateSolidBrush(RGB(255, 220, 0));
	m_brushes[(int)BrushType::Red] = ::CreateSolidBrush(RGB(255, 40, 40));
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 40, 40));
	m_pens[(int)PenType::DarkRed] = ::CreatePen(PS_SOLID, 1, RGB(120, 0, 0));
	m_pens[(int)PenType::Yellow] = ::CreatePen(PS_SOLID, 1, RGB(255, 220, 0));
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(40, 200, 80));
	m_pens[(int)PenType::White1] = ::CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	m_pens[(int)PenType::White2] = ::CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
	m_pens[(int)PenType::White3] = ::CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
	m_pens[(int)PenType::Gray] = ::CreatePen(PS_SOLID, 1, RGB(120, 120, 120));
}

void ResourceManager::RegisterFonts()
{
	//HFONT CreateFontW(
	//	int     cHeight,          // 1  ≥Ù¿Ã
	//	int     cWidth,           // 2  ∆¯
	//	int     cEscapement,      // 3  ±€¡Ÿ ±‚øÔ±‚ ∞¢µµ
	//	int     cOrientation,     // 4  ±€¿⁄ «œ≥™«œ≥™¿« ∞¢µµ
	//	int     cWeight,          // 5  ±Ω±‚
	//	DWORD   bItalic,          // 6  ±‚øÔ¿”
	//	DWORD   bUnderline,       // 7  πÿ¡Ÿ
	//	DWORD   bStrikeOut,       // 8  √Îº“º±
	//	DWORD   iCharSet,         // 9  πÆ¿⁄ ¡˝«’
	//	DWORD   iOutPrecision,    // 10 √‚∑¬ ¡§π–µµ
	//	DWORD   iClipPrecision,   // 11 ≈¨∏Æ«Œ ¡§π–µµ
	//	DWORD   iQuality,         // 12 ∑ª¥ı∏µ «∞¡˙
	//	DWORD   iPitchAndFamily,  // 13 ∞Ì¡§∆¯ ø©∫Œ, ∞Ëø≠
	//	LPCWSTR pszFaceName       // 14 ∆˘∆Æ ¿Ã∏ß
	//);
	m_fonts[(int)FontType::TITLE] = ::CreateFontW(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"∏º¿∫ ∞ÌµÒ");
	m_fonts[(int)FontType::SUBTITLE] = ::CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"∏º¿∫ ∞ÌµÒ");
}

void ResourceManager::RegisterFonts()
{
	// ÏãúÏä§ÌÖúÏóê ÏÑ§ÏπòÌïòÏßÄ ÏïäÍ≥† Ïù¥ ÌîÑÎ°úÏÑ∏Ïä§ÏóêÏÑúÎßå Ïì∞ÎèÑÎ°ù Îì±Î°ù
	m_fontPath = m_resPath / L"Font" / L"DungGeunMo.ttf";
	::AddFontResourceExW(m_fontPath.c_str(), FR_PRIVATE, nullptr);
}

void ResourceManager::ReleaseFonts()
{
	::RemoveFontResourceExW(m_fontPath.c_str(), FR_PRIVATE, nullptr);
}

void ResourceManager::Release()
{
	ReleaseFonts();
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
	LoadTexture(L"Player", L"Texture\\water_player.bmp");
	LoadTexture(L"Player_m", L"Texture\\water_player_m.bmp");
	LoadTexture(L"Player_walk", L"Texture\\water_walk_sheet.bmp");
	LoadTexture(L"Player_splash", L"Texture\\water_splash_sheet.bmp");

	// Î≥¥ÏÉÅ / ÏÇ¨Í±¥ / Ìú¥Ïãù Î∞© Í∑∏Î¶º
	LoadTexture(L"Chest_closed", L"Texture\\chest_closed.bmp");
	LoadTexture(L"Chest_open", L"Texture\\chest_open.bmp");
	LoadTexture(L"Campfire_0", L"Texture\\campfire_0.bmp");
	LoadTexture(L"Campfire_1", L"Texture\\campfire_1.bmp");
	LoadTexture(L"Heart", L"Texture\\heart.bmp");
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

