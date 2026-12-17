#pragma once
#include "Inventory.h"

class InventoryManager
{
	DECLARE_SINGLE(InventoryManager);
public:
	void Init();
public:
	Inventory& GetInventory() { return m_inventory; }
private:
	Inventory m_inventory;
};

