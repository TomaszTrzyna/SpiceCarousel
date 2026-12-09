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
