#include "core/RecipeCommands.hpp"

// Podzial argumentow wedlug separatora '|'.
static std::vector<std::string> split(const std::string& input) {

    std::vector<std::string> fields;
    std::size_t start = 0;

    while (true) {
        std::size_t end = input.find('|', start);
        fields.push_back(input.substr(start, end - start));
        if (end == std::string::npos)
            break;
        start = end + 1;
    }
    return fields;
}

CommandResult executeRecipeCommand(const std::string& input, RecipeManager& recipes, bool& changed) {

    changed = false;
    if (input == "recipe" || input == "recipe help") {
        return {
            ExecutionCode::Success,
            "recipe add <name>\n"
            "recipe remove <name>\n"
            "recipe rename <old>|<new>\n"
            "recipe set <recipe>|<spice>|<amount>|<unit>\n"
            "recipe unset <recipe>|<spice>\n"
            "recipe show <name>\n"
            "recipe check <name>\n"
            "recipe list",
            0
        };
    }

    if (input == "recipe list") {
        std::string message;
        for (const Recipe& recipe : recipes.getRecipes())
            message += recipe.name + "\n";
        return {ExecutionCode::Success, message, 0};
    }

    if (input.compare(0, 7, "recipe ") != 0)
        return {ExecutionCode::InvalidCommand,
                "Nieznane polecenie", 0};

    std::size_t separator = input.find(' ', 7);

    if (separator == std::string::npos)
        return {ExecutionCode::InvalidCommand,
                "Brak argumentow", 0};

    std::string action = input.substr(7, separator - 7);

    auto fields = split(input.substr(separator + 1));

    if (action == "show" && fields.size() == 1) {
        const Recipe* recipe = recipes.findRecipe(fields[0]);

        if (recipe == nullptr)
            return {ExecutionCode::NotFound,"Nie znaleziono przepisu", 0};

        std::string message;

        for (const Ingredient& ingredient : recipe->ingredients) {
            message += ingredient.name + "|" + ingredient.amount + "|" + ingredient.unit + "\n";
        }

        return {ExecutionCode::Success, message, 0};
    }

    bool success = false;

    if (action == "add" && fields.size() == 1) {
        success = recipes.addRecipe(fields[0]);
    } else if (action == "remove" && fields.size() == 1) {
        success = recipes.removeRecipe(fields[0]);
    } else if (action == "rename" && fields.size() == 2) {
        success = recipes.renameRecipe(fields[0], fields[1]);
    } else if (action == "set" && fields.size() == 4) {
        success = recipes.setIngredient(fields[0],{fields[1], fields[2], fields[3]});
    } else if (action == "unset" && fields.size() == 2) {
        success = recipes.removeIngredient(fields[0], fields[1]);
    } else {
        return {ExecutionCode::InvalidCommand,"Nieprawidlowa skladnia", 0};
    }

    if (!success)
        return {ExecutionCode::InvalidOperation,"Operacja niedozwolona", 0};

    changed = true;
    return {ExecutionCode::Success,"Zaktualizowano przepisy", 0};
}

std::string checkRecipe(const Recipe& recipe,const InventoryManager& inventory) {
    if (recipe.ingredients.empty()) {
        return "Przepis nie zawiera skladnikow.";
    }

    int available = 0;
    int missing = 0;

    std::string result = "Przepis: " + recipe.name + "\n\n";

    for (const Ingredient& ingredient : recipe.ingredients) {
        int slot = inventory.findSlotByName(ingredient.name);

        result += ingredient.name + " - ";
        result += ingredient.amount + " ";
        result += ingredient.unit + " - ";

        if (slot >= 1) {
            result += "miejsce " + std::to_string(slot);
            available++;
        } else {
            result += "BRAK";
            missing++;
        }

        result += "\n";
    }

    result += "\nDostepne: ";
    result += std::to_string(available);
    result += "/";
    result += std::to_string(available + missing);

    result += "\nBrakujace: ";
    result += std::to_string(missing);

    return result;
}

CommandResult checkRecipeByName(const std::string& name, const RecipeManager& recipes, const InventoryManager& inventory) {
    if (name.empty()) {
        return {ExecutionCode::InvalidCommand,"Podaj nazwe przepisu.",0};
    }

    const Recipe* recipe = recipes.findRecipe(name);

    if (recipe == nullptr) {
        return {ExecutionCode::NotFound,"Nie znaleziono przepisu.",0};
    }

    return {ExecutionCode::Success,checkRecipe(*recipe, inventory),0
    };
}