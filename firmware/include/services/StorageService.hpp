#pragma once
#include "core/InventoryManager.hpp"
#include "core/RecipeManager.hpp"

class StorageService {
public:
    bool saveInventory(const InventoryManager& inventory);
    bool loadInventory(InventoryManager& inventory);
    bool saveRecipes(const RecipeManager& recipes);
    bool loadRecipes(RecipeManager& recipes);
};
