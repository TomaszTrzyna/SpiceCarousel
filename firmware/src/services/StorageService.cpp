#include <Arduino.h>
#include <Preferences.h>
#include "services/StorageService.hpp"

bool StorageService::saveInventory(const InventoryManager& inventory) {

    String data = "SC1\n";

    // Zamiana magazynu na tekst
    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        std::string name = inventory.getSpiceName(slot);
        if (name.length() > 0) {
            if (!data.concat(name.c_str())) {
                return false;
            }
        }
        if (!data.concat('\n')) {
            return false;
        }
         }
    // Otwarcie pamieci
    Preferences preferences;

    if (!preferences.begin("spicecarousel", false)) {
        return false;
    }

    // Zapis danych
    size_t written = preferences.putString("inventory", data);
    // Zamkniecie pamieci
    preferences.end();

    return written == data.length();
}


bool StorageService::loadInventory(InventoryManager& inventory) {

    Preferences preferences;

    // Otwarcie pamieci
    if (!preferences.begin("spicecarousel", false)) {
        return false;
    }

    // Sprawdzenie, czy istnieja zapisane dane
    if (!preferences.isKey("inventory")) {
        preferences.end();
        inventory = InventoryManager();
        return true;
    }

    // Odczyt danych
    String data = preferences.getString("inventory", "");

    preferences.end();

    // Sprawdzenie wersji formatu
    if (!data.startsWith("SC1\n")) {
        return false;
    }

    // Tymczasowy magazyn
    InventoryManager loadedInventory;

    int start = 4;

    // Odtwarzanie kolejnych przypraw
    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        int end = data.indexOf('\n', start);

        if (end == -1) {
            return false;
        }

        String name = data.substring(start, end);

        if (name.length() > 0) {
            if (!loadedInventory.addSpice(slot, std::string(name.c_str()))) {
                return false;
            }
        }
        start = end + 1;
         }

    // Sprawdzenie, czy odczytano caly zapis
    if (start != data.length()) {
        return false;
    }

    // Zastapienie magazynu odczytanymi danymi
    inventory = loadedInventory;

    return true;
}
