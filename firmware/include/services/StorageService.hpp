#pragma once
#include "core/InventoryManager.hpp"

class StorageService {
public:
    bool saveInventory(const InventoryManager& inventory);

    bool loadInventory(InventoryManager& inventory);
};
