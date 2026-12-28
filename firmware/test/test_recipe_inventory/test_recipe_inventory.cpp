#include <unity.h>
#include <string>
#include "core/InventoryManager.hpp"
#include "core/RecipeManager.hpp"
#include "core/RecipeCommands.hpp"
#include "domain/Recipe.hpp"

void setUp() {
}

void tearDown() {
}

void test_all_ingredients_available() {
    InventoryManager inventory;

    inventory.addSpice(1, "Sol");
    inventory.addSpice(2, "Pieprz");

    Recipe recipe;
    recipe.name = "Zupa";
    recipe.ingredients.push_back({"Sol", "1", "g"});
    recipe.ingredients.push_back({"Pieprz", "2", "g"});

    std::string result = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(result.find("Dostepne: 2/2") != std::string::npos);
    TEST_ASSERT_TRUE(result.find("Brakujace: 0") != std::string::npos);
}

void test_missing_ingredient() {
    InventoryManager inventory;

    inventory.addSpice(1, "Sol");

    Recipe recipe;
    recipe.name = "Zupa";
    recipe.ingredients.push_back({"Sol", "1", "g"});
    recipe.ingredients.push_back({"Pieprz", "2", "g"});

    std::string result = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(result.find("Pieprz - 2 g - BRAK") != std::string::npos);
    TEST_ASSERT_TRUE(result.find("Dostepne: 1/2") != std::string::npos);
    TEST_ASSERT_TRUE(result.find("Brakujace: 1") != std::string::npos);
}

void test_recipe_empty_inventory() {
    InventoryManager inventory;

    Recipe recipe;
    recipe.name = "Zupa";
    recipe.ingredients.push_back({"Sol", "1", "g"});
    recipe.ingredients.push_back({"Pieprz", "2", "g"});

    std::string result = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(result.find("Dostepne: 0/2") != std::string::npos);
    TEST_ASSERT_TRUE(result.find("Brakujace: 2") != std::string::npos);
}

void test_recipe_without_ingredients() {
    InventoryManager inventory;

    Recipe recipe;
    recipe.name = "Pusty";

    std::string result = checkRecipe(recipe, inventory);

    TEST_ASSERT_EQUAL_STRING("Przepis nie zawiera skladnikow.",result.c_str());
}

void test_recipe_case_insensitive() {
    InventoryManager inventory;

    inventory.addSpice(5, "Pieprz");

    Recipe recipe;
    recipe.name = "Zupa";
    recipe.ingredients.push_back({"PIEPRZ", "2", "g"});

    std::string result = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(result.find("miejsce 5") != std::string::npos);
    TEST_ASSERT_TRUE(result.find("Dostepne: 1/1") != std::string::npos);
}

void test_recipe_after_inventory_change() {
    InventoryManager inventory;

    inventory.addSpice(1, "Sol");

    Recipe recipe;
    recipe.name = "Zupa";
    recipe.ingredients.push_back({"Sol", "1", "g"});

    std::string before = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(before.find("miejsce 1") != std::string::npos);

    inventory.removeSpice(1);
    inventory.addSpice(8, "Sol");

    std::string after = checkRecipe(recipe, inventory);

    TEST_ASSERT_TRUE(after.find("miejsce 8") != std::string::npos);
    TEST_ASSERT_TRUE(after.find("miejsce 1") == std::string::npos);
}

void test_recipe_not_found() {
    InventoryManager inventory;
    RecipeManager recipes;
    CommandResult result = checkRecipeByName("Spaghetti",recipes,inventory);

    TEST_ASSERT_FALSE(result.ok());
    TEST_ASSERT_TRUE(result.code == ExecutionCode::NotFound);
}

void test_recipe_check_empty_name() {
    InventoryManager inventory;
    RecipeManager recipes;
    CommandResult result = checkRecipeByName("",recipes,inventory);

    TEST_ASSERT_FALSE(result.ok());
    TEST_ASSERT_TRUE(result.code == ExecutionCode::InvalidCommand);
}

void test_recipe_check_by_name() {
    InventoryManager inventory;
    RecipeManager recipes;

    inventory.addSpice(16, "Oregano");
    recipes.addRecipe("Pizza");
    recipes.setIngredient("Pizza",{"Oregano", "2", "g"});

    CommandResult result = checkRecipeByName("Pizza",recipes,inventory);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(result.message.find("miejsce 16") != std::string::npos);
    TEST_ASSERT_TRUE(result.message.find("Dostepne: 1/1") != std::string::npos);
}

int main(int argc, char** argv) {
    UNITY_BEGIN();

    RUN_TEST(test_all_ingredients_available);
    RUN_TEST(test_missing_ingredient);
    RUN_TEST(test_recipe_empty_inventory);
    RUN_TEST(test_recipe_without_ingredients);
    RUN_TEST(test_recipe_case_insensitive);
    RUN_TEST(test_recipe_after_inventory_change);
    RUN_TEST(test_recipe_not_found);
    RUN_TEST(test_recipe_check_empty_name);
    RUN_TEST(test_recipe_check_by_name);

    return UNITY_END();
}