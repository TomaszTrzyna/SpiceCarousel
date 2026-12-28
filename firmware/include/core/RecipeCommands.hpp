#pragma once
#include "core/RecipeManager.hpp"
#include "domain/CommandResult.hpp"
#include "core/InventoryManager.hpp"
#include "domain/Recipe.hpp"

CommandResult executeRecipeCommand(const std::string& input, RecipeManager& recipes, bool& changed);

std::string checkRecipe(const Recipe& recipe,const InventoryManager& inventory);

CommandResult checkRecipeByName(const std::string& name, const RecipeManager& recipes, const InventoryManager& inventory);