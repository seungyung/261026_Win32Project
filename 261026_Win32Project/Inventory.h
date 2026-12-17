#pragma once
#include <array>
#include <vector>
#include <memory>

#include "BattleSettings.h"
#include "IEatable.h"

using std::array;
using std::vector;
using std::unique_ptr;
using std::move;

class Inventory
{
public:
	Inventory() {};
public:
	const array<unique_ptr<IEatable>,Layout::CHOICE_COUNT>& GetElements() const { return m_elements; }
	void AddElement(unique_ptr<IEatable> eatable, int idx) { m_elements[idx] = move(eatable); }
	void RemoveElement(int idx) 
	{
		for (int i = idx; i < (int)m_elements.size() - 1; ++i)
			m_elements[i] = move(m_elements[i + 1]);

		m_elements.back().reset();
	}
private:
	array<unique_ptr<IEatable>, Layout::CHOICE_COUNT> m_elements;
};

