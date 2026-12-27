#pragma once
#include "domain/Recipe.hpp"

class RecipeManager {
private:
    std::vector<Recipe> recipes;
    int findIndex(const std::string& name) const;

    static bool validField(const std::string& value, std::size_t maxLength);
    static bool sameName(const std::string& a, const std::string& b);

public:
    static constexpr int MAX_RECIPES = 10;
    static constexpr int MAX_INGREDIENTS = 12;
    static constexpr int MAX_DATA_SIZE = 3500;

    bool addRecipe(const std::string& name);
    bool removeRecipe(const std::string& name);
    bool renameRecipe(const std::string& oldName, const std::string& newName);
    bool setIngredient(const std::string& recipeName, const Ingredient& ingredient);
    bool removeIngredient(const std::string& recipeName, const std::string& ingredientName);

    const Recipe* findRecipe(const std::string& name) const;
    const std::vector<Recipe>& getRecipes() const;

    int getCount() const;

    std::string serialize() const;
    bool deserialize(const std::string& data);
};