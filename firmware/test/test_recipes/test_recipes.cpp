#include <unity.h>
#include "core/RecipeManager.hpp"
#include "core/RecipeCommands.hpp"

void setUp() {}
void tearDown() {}
void test_add_recipe() {
    RecipeManager manager;

    TEST_ASSERT_EQUAL_INT(0, manager.getCount());
    TEST_ASSERT_TRUE(manager.addRecipe("Curry"));
    TEST_ASSERT_FALSE(manager.addRecipe("CURRY"));
    TEST_ASSERT_FALSE(manager.addRecipe(""));
    TEST_ASSERT_EQUAL_INT(1, manager.getCount());
    TEST_ASSERT_NOT_NULL(manager.findRecipe("curry"));
    TEST_ASSERT_NULL(manager.findRecipe("Pizza"));
}

void test_rename_and_remove_recipe() {
    RecipeManager manager;

    manager.addRecipe("Curry");
    manager.addRecipe("Pizza");
    manager.setIngredient("Curry", {"Pieprz", "2", "g"});

    TEST_ASSERT_FALSE(manager.renameRecipe("Curry", "Pizza"));
    TEST_ASSERT_TRUE(manager.renameRecipe("Curry", "Kurczak curry"));
    TEST_ASSERT_NULL(manager.findRecipe("Curry"));

    const Recipe* recipe = manager.findRecipe("Kurczak curry");

    TEST_ASSERT_NOT_NULL(recipe);
    TEST_ASSERT_EQUAL_INT(1, recipe->ingredients.size());
    TEST_ASSERT_TRUE(manager.removeRecipe("Kurczak curry"));
    TEST_ASSERT_FALSE(manager.removeRecipe("Kurczak curry"));
    TEST_ASSERT_EQUAL_INT(1, manager.getCount());
}

void test_set_ingredient() {
    RecipeManager manager;
    manager.addRecipe("Curry");

    TEST_ASSERT_TRUE(manager.setIngredient("Curry", {"Papryka", "1", "g"}));
    TEST_ASSERT_TRUE(manager.setIngredient("Curry", {"Papryka", "3", "g"}));

    const Recipe* recipe = manager.findRecipe("Curry");

    TEST_ASSERT_NOT_NULL(recipe);
    TEST_ASSERT_EQUAL_INT(1, recipe->ingredients.size());

    TEST_ASSERT_EQUAL_STRING("3", recipe->ingredients[0].amount.c_str());
}

void test_remove_ingredient() {
    RecipeManager manager;

    manager.addRecipe("Curry");
    manager.setIngredient("Curry", {"Papryka", "2", "g"});

    TEST_ASSERT_TRUE(manager.removeIngredient("Curry", "Papryka"));
    TEST_ASSERT_FALSE(manager.removeIngredient("Curry", "Papryka"));
    TEST_ASSERT_TRUE(manager.findRecipe("Curry")->ingredients.empty());
}

void test_validation() {
    RecipeManager manager;

    TEST_ASSERT_FALSE(manager.addRecipe("Curry|Pizza"));
    TEST_ASSERT_FALSE(manager.addRecipe("Curry\nPizza"));
    TEST_ASSERT_FALSE(manager.addRecipe(std::string(61, 'a')));

    manager.addRecipe("Curry");

    TEST_ASSERT_FALSE(manager.setIngredient("Curry", {"", "2", "g"}));
    TEST_ASSERT_FALSE(manager.setIngredient("Curry", {"Sol", "", "g"}));
    TEST_ASSERT_FALSE(manager.setIngredient("Curry", {"Sol", "2", ""}));
    TEST_ASSERT_FALSE(manager.setIngredient("Pizza", {"Sol", "2", "g"}));
    TEST_ASSERT_TRUE(manager.setIngredient("Curry", {"Sol", "1/2", "lyzeczka"}));
}

void test_limits() {
    RecipeManager manager;

    for (int i = 0; i < RecipeManager::MAX_RECIPES; i++) {
        TEST_ASSERT_TRUE(manager.addRecipe("Recipe" + std::to_string(i)));
    }

    TEST_ASSERT_FALSE(manager.addRecipe("Extra"));

    for (int i = 0; i < RecipeManager::MAX_INGREDIENTS; i++) {
        TEST_ASSERT_TRUE(manager.setIngredient("Recipe0",{"Spice" + std::to_string(i), "1", "g"}));
    }

    TEST_ASSERT_FALSE(manager.setIngredient("Recipe0", {"Extra", "1", "g"}));
    // Aktualizacja jest mozliwa nawet przy pelnej liscie.
    TEST_ASSERT_TRUE(manager.setIngredient("Recipe0", {"Spice0", "2", "g"}));
}

void test_serialization_roundtrip() {
    RecipeManager original;
    RecipeManager restored;

    original.addRecipe("Kurczak curry");
    original.addRecipe("Pizza");
    original.setIngredient("Kurczak curry", {"Papryka", "1/2", "lyzeczka"});
    original.setIngredient("Kurczak curry", {"Sol", "2", "g"});

    TEST_ASSERT_TRUE(restored.deserialize(original.serialize()));
    TEST_ASSERT_EQUAL_INT(2, restored.getCount());

    const Recipe* recipe = restored.findRecipe("Kurczak curry");

    TEST_ASSERT_NOT_NULL(recipe);
    TEST_ASSERT_EQUAL_INT(2, recipe->ingredients.size());
    TEST_ASSERT_EQUAL_STRING("1/2", recipe->ingredients[0].amount.c_str());
    TEST_ASSERT_EQUAL_STRING("lyzeczka", recipe->ingredients[0].unit.c_str());
    TEST_ASSERT_TRUE(restored.findRecipe("Pizza")->ingredients.empty());
    TEST_ASSERT_TRUE(restored.deserialize("RC1\n"));
    TEST_ASSERT_EQUAL_INT(0, restored.getCount());
}

void test_invalid_serialization() {
    RecipeManager manager;

    manager.addRecipe("Curry");

    TEST_ASSERT_FALSE(manager.deserialize(""));
    TEST_ASSERT_FALSE(manager.deserialize("RC2\n"));
    TEST_ASSERT_FALSE(manager.deserialize("RC1\nR|Pizza"));
    TEST_ASSERT_FALSE(manager.deserialize("RC1\nI|Pieprz|1|g\n"));
    TEST_ASSERT_FALSE(manager.deserialize("RC1\nR|Pizza\nI|Sol|2|g\nI|SOL|3|g\n"));
    TEST_ASSERT_FALSE(manager.deserialize(std::string(3501, 'a')));
    TEST_ASSERT_EQUAL_INT(1, manager.getCount());
    TEST_ASSERT_NOT_NULL(manager.findRecipe("Curry"));
}

void test_recipe_write_commands() {
    RecipeManager manager;
    bool changed = false;

    CommandResult result = executeRecipeCommand("recipe add Kurczak curry", manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(changed);

    result = executeRecipeCommand("recipe set Kurczak curry|Papryka|2|g",manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(changed);

    result = executeRecipeCommand("recipe rename Kurczak curry|Curry",manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(changed);

    result = executeRecipeCommand("recipe unset Curry|Papryka", manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(changed);

    result = executeRecipeCommand("recipe remove Curry", manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_TRUE(changed);
    TEST_ASSERT_EQUAL_INT(0, manager.getCount());
}

void test_recipe_read_and_invalid_commands() {
    RecipeManager manager;
    bool changed = true;

    manager.addRecipe("Curry");
    manager.setIngredient("Curry", {"Pieprz", "2", "g"});

    CommandResult result = executeRecipeCommand("recipe list", manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_FALSE(changed);
    TEST_ASSERT_EQUAL_STRING("Curry\n", result.message.c_str());

    result = executeRecipeCommand("recipe show Curry", manager, changed);

    TEST_ASSERT_TRUE(result.ok());
    TEST_ASSERT_FALSE(changed);
    TEST_ASSERT_EQUAL_STRING("Pieprz|2|g\n", result.message.c_str());

    result = executeRecipeCommand("recipe set Curry|Pieprz", manager, changed);

    TEST_ASSERT_FALSE(result.ok());
    TEST_ASSERT_FALSE(changed);

    result = executeRecipeCommand("recipe show Pizza", manager, changed);

    TEST_ASSERT_FALSE(result.ok());
    TEST_ASSERT_FALSE(changed);

    result = executeRecipeCommand("recipe add Curry", manager, changed);

    TEST_ASSERT_FALSE(result.ok());
    TEST_ASSERT_FALSE(changed);
}

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_add_recipe);
    RUN_TEST(test_rename_and_remove_recipe);
    RUN_TEST(test_set_ingredient);
    RUN_TEST(test_remove_ingredient);
    RUN_TEST(test_validation);
    RUN_TEST(test_limits);
    RUN_TEST(test_serialization_roundtrip);
    RUN_TEST(test_invalid_serialization);
    RUN_TEST(test_recipe_write_commands);
    RUN_TEST(test_recipe_read_and_invalid_commands);

    return UNITY_END();
}
