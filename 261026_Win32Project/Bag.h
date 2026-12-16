#pragma once
#include <array>
#include <vector>
#include <memory>

#include "BattleSettings.h"
#include "IEatable.h"

using std::array;
using std::vector;
using std::unique_ptr;

class Bag
{
public:
	Bag() : m_elements(vector<unique_ptr<IEatable>>(Layout::CHOICE_COUNT)) {}
public:
	const vector<unique_ptr<IEatable>>& GetElements() const { return m_elements; }
	void AddElement(unique_ptr<IEatable> eatable) { m_elements.push_back(std::move(eatable)); }
private:
	vector<unique_ptr<IEatable>> m_elements;
};

