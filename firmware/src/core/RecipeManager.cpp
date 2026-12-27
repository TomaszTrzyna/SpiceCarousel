#include "core/RecipeManager.hpp"
#include <cctype>
#include <sstream>

bool RecipeManager::validField(const std::string& value,std::size_t maxLength) {
    if (value.empty() || value.size() > maxLength)
        return false;

    if (value.front() == ' ' || value.back() == ' ')
        return false;

    for (unsigned char c : value) {
        if (c < 32 || c == 127 || c == '|')
            return false;
    }
    return true;
}

bool RecipeManager::sameName(const std::string& a,const std::string& b) {
    if (a.size() != b.size())
        return false;

    for (std::size_t i = 0; i < a.size(); i++) {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
            return false;
    }
    return true;
}

int RecipeManager::findIndex(const std::string& name) const {
    for (std::size_t i = 0; i < recipes.size(); i++) {
        if (sameName(recipes[i].name, name))
            return static_cast<int>(i);
    }
    return -1;
}

const Recipe* RecipeManager::findRecipe(const std::string& name) const {
    int index = findIndex(name);
    if (index == -1)
        return nullptr;
    return &recipes[index];
}

const std::vector<Recipe>&RecipeManager::getRecipes() const {
    return recipes;
}

int RecipeManager::getCount() const {
    return static_cast<int>(recipes.size());
}


bool RecipeManager::addRecipe(const std::string& name) {

    if (!validField(name, 60))
        return false;

    if (findIndex(name) != -1)
        return false;

    if (recipes.size() >= MAX_RECIPES)
        return false;

    recipes.push_back({name, {}});
    return true;
}

bool RecipeManager::removeRecipe(const std::string& name) {
    int index = findIndex(name);

    if (index == -1)
        return false;

    recipes.erase(recipes.begin() + index);
    return true;
}

bool RecipeManager::renameRecipe(const std::string& oldName, const std::string& newName) {
    int index = findIndex(oldName);
    int existing = findIndex(newName);

    if (index == -1 || !validField(newName, 60))
        return false;

    if (existing != -1 && existing != index)
        return false;

    recipes[index].name = newName;

    return true;
}

bool RecipeManager::setIngredient(const std::string& recipeName, const Ingredient& ingredient) {
    int index = findIndex(recipeName);

    if (index == -1)
        return false;

    if (!validField(ingredient.name, 100) || !validField(ingredient.amount, 16) || !validField(ingredient.unit, 24))
        return false;

    auto& ingredients = recipes[index].ingredients;

    // Aktualizacja istniejacego skladnika.
    for (Ingredient& current : ingredients) {

        if (sameName(current.name, ingredient.name)) {
            current = ingredient;
            return true;
        }
    }

    // Dodanie nowego skladnika.
    if (ingredients.size() >= MAX_INGREDIENTS)
        return false;

    ingredients.push_back(ingredient);
    return true;
}

bool RecipeManager::removeIngredient(const std::string& recipeName, const std::string& ingredientName) {
    int index = findIndex(recipeName);

    if (index == -1)
        return false;

    auto& ingredients = recipes[index].ingredients;

    for (auto it = ingredients.begin(); it != ingredients.end(); ++it) {
        if (sameName(it->name, ingredientName)) {
            ingredients.erase(it);
            return true;
        }
    }
    return false;
}

std::string RecipeManager::serialize() const {

    std::string data = "RC1\n";

    for (const Recipe& recipe : recipes) {
        data += "R|" + recipe.name + "\n";

        for (const Ingredient& ingredient : recipe.ingredients) {
            data += "I|" + ingredient.name + "|" +
                    ingredient.amount + "|" +
                    ingredient.unit + "\n";
             }
    }
    return data;
}

bool RecipeManager::deserialize(const std::string& data) {
    if (data.size() > MAX_DATA_SIZE || data.compare(0, 4, "RC1\n") != 0 || data.back() != '\n')
        return false;

    RecipeManager loaded;

    std::istringstream input(data.substr(4));
    std::string line;
    std::string currentRecipe;

    while (std::getline(input, line)) {
        if (line.compare(0, 2, "R|") == 0) {
            currentRecipe = line.substr(2);
            if (!loaded.addRecipe(currentRecipe))
                return false;
        } else if (line.compare(0, 2, "I|") == 0) {
            std::istringstream row(line.substr(2));
            Ingredient ingredient;
            if (!std::getline(row, ingredient.name, '|') ||
                !std::getline(row, ingredient.amount, '|') ||
                !std::getline(row, ingredient.unit))
                return false;
            const Recipe* recipe =
                loaded.findRecipe(currentRecipe);
            if (recipe == nullptr)
                return false;
            std::size_t before = recipe->ingredients.size();
            if (!loaded.setIngredient(currentRecipe, ingredient))
                return false;
            // Odrzucenie powtorzonego skladnika w zapisie.
            if (recipe->ingredients.size() != before + 1)
                return false;
        } else {
            return false;
        }
    }
    recipes = loaded.recipes;
    return true;
}
