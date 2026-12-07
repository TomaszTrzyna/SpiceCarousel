#include "core/InventoryManager.hpp"
#include <cctype>

bool InventoryManager::addSpice(int slot, const std::string& name) {
    // Sprawdzenie poprawności danych
    if (slot < 1 || slot > MAX_SLOTS || !isValidName(name)) {
        return false;
    }

    // Sprawdzenie zajętości miejsca
    if (isSlotOccupied(slot)) {
        return false;
    }

    // Sprawdzenie czy przyprawa już istnieje
    for (const Spice& spice : spices) {
        if (equalsIgnoreCase(spice.getName(), name)) {
            return false;
        }
    }
    // Dodanie nowej przyprawy
    spices.emplace_back(slot, name);
    return true;
}

int InventoryManager::findSlotByName(const std::string& name) const {
    for (const Spice& spice : spices) {
        if (equalsIgnoreCase(spice.getName(), name)) {
            return spice.getSlot();
        }
    }
    return -1;
}

int InventoryManager::getCount() const {
    return static_cast<int>(spices.size());
}

bool InventoryManager::isSlotOccupied(int slot) const {
    for (const Spice& spice : spices) {
        if (spice.getSlot() == slot) {
            return true;
        }
    }
    return false;
}

bool InventoryManager::removeSpice(int slot) {

    for (size_t i = 0; i < spices.size(); i++) {

        if (spices[i].getSlot() == slot) {
            spices.erase(spices.begin() + i);
            return true;
        }
    }

    return false;
}

bool InventoryManager::renameSpice(int slot, const std::string& newName) {
    // Nazwa nie moze byc pusta
    if (!isValidName(newName)) {
        return false;
    }

    // Sprawdzenie, czy nazwa jest juz zajeta
    int existingSlot = findSlotByName(newName);

    if (existingSlot != -1 && existingSlot != slot) {
        return false;
    }

    // Wyszukanie przyprawy i zmiana jej nazwy
    for (Spice& spice : spices) {

        if (spice.getSlot() == slot) {
            spice.setName(newName);
            return true;
        }
    }
    return false;
}

std::string InventoryManager::getSpiceName(int slot) const
{
    for (const Spice& spice : spices)
    {
        if (spice.getSlot() == slot)
        {
            return spice.getName();
        }
    }
    return "";
}

bool InventoryManager::isValidName(const std::string& name) {

    if (name.empty() || name.length() > 100) {
        return false;
    }

    if (name.find('\n') != std::string::npos ||
        name.find('\r') != std::string::npos ||
        name.find('\0') != std::string::npos) {

        return false;
        }

    return true;
}

void InventoryManager::clearInventory() {
    spices.clear();
}

bool InventoryManager::equalsIgnoreCase(
    const std::string& first,
    const std::string& second
) {
    if (first.size() != second.size()) {
        return false;
    }

    for (std::size_t i = 0; i < first.size(); i++) {

        if (std::tolower(static_cast<unsigned char>(first[i])) !=
            std::tolower(static_cast<unsigned char>(second[i]))) {

            return false;
            }
    }

    return true;
}