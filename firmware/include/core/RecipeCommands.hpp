#pragma once
#include "core/RecipeManager.hpp"
#include "domain/CommandResult.hpp"

CommandResult executeRecipeCommand(const std::string& input, RecipeManager& recipes, bool& changed);