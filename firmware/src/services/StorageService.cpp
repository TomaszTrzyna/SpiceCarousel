#include <Arduino.h>
#include <Preferences.h>
#include "services/StorageService.hpp"
#include "services/InventoryCodec.hpp"

bool StorageService::saveInventory(const InventoryManager& inventory)
{
    Preferences preferences;
    if (!preferences.begin("spicecarousel", false))
    {
        return false;
    }

    std::string data = InventoryCodec::encode(inventory);

    bool success = preferences.putString("inventory", data.c_str()) > 0;

    preferences.end();

    return success;
}

bool StorageService::loadInventory(InventoryManager& inventory)
{
    Preferences preferences;

    // Otwarcie pamieci
    if (!preferences.begin("spicecarousel", false)) {
        return false;
    }

    // Sprawdzenie, czy istnieja zapisane dane
    if (!preferences.isKey("inventory")) {
        preferences.end();
        inventory.clearInventory();
        return true;
    }

    // Odczyt danych
    String data = preferences.getString("inventory", "");

    preferences.end();

    return InventoryCodec::decode(std::string(data.c_str()), inventory);
}

bool StorageService::saveRecipes(const RecipeManager& recipes) {
    std::string data = recipes.serialize();

    if (data.size() > RecipeManager::MAX_DATA_SIZE)
        return false;

    Preferences preferences;
    if (!preferences.begin("spicecarousel", false))
        return false;

    bool success = preferences.putString("recipes", data.c_str()) > 0;
    preferences.end();

    return success;
}

bool StorageService::loadRecipes(RecipeManager& recipes) {

    Preferences preferences;
    if (!preferences.begin("spicecarousel", false))
        return false;

    if (!preferences.isKey("recipes")) {
        preferences.end();

        recipes = RecipeManager{};
        return true;
    }

    String data = preferences.getString("recipes", "");
    preferences.end();

    return recipes.deserialize(std::string(data.c_str()));
}
