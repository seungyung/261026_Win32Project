#include "pch.h"
#include "ContentLibrary.h"
#include "MapGenerator.h"

ContentLibrary::ContentLibrary(const vector<int>& ids) : m_source(ids)
{

}

int ContentLibrary::Draw()
{
	if (m_source.empty())
		return -1;

	if (m_remaining.empty())
	{
		m_remaining = m_source;
		MapGenerator::Shuffle(m_remaining);
	}

	int id = m_remaining.back();
	m_remaining.pop_back();
	return id;
}
