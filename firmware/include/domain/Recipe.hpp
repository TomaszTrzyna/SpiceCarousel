#pragma once
#include <string>
#include <vector>

struct Ingredient
{
    std::string name;
    std::string amount;
    std::string unit;
};

struct Recipe
{
    std::string name;
    std::vector<Ingredient> ingredients;
};