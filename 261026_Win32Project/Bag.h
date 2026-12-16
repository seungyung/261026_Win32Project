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
	Bag() {};
public:
	const array<unique_ptr<IEatable>,Layout::CHOICE_COUNT>& GetElements() const { return m_elements; }
	void AddElement(unique_ptr<IEatable> eatable, int idx) { m_elements[idx] = std::move(eatable); }
private:
	array<unique_ptr<IEatable>, Layout::CHOICE_COUNT> m_elements;
};

