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
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
}

void ResourceManager::RegisterFonts()
{
	// 시스템에 설치하지 않고 이 프로세스에서만 쓰도록 등록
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
	{
		::DeleteObject(m_pens[i]);
	}
	for (int i = 1; i < (int)BrushType::END; ++i)
	{
		::DeleteObject(m_brushes[i]);
	}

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

	// 보상 / 사건 / 휴식 방 그림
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

