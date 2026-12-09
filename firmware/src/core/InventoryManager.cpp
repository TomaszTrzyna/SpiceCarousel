#include "core/InventoryManager.hpp"
#include <cctype>


bool InventoryManager::addSpice(int slot, const std::string& name, const std::string& uid) {
    if (slot < 1 || slot > MAX_SLOTS)
        return false;

    if (!isValidName(name))
        return false;

    if (isSlotOccupied(slot))
        return false;

    if (findSlotByName(name) != -1)
        return false;

    if (!uid.empty()) {
        if (!isValidUid(uid))
            return false;

        if (findSlotByUid(uid) != -1)
            return false;
    }

    spices.emplace_back(slot, name, uid);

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

bool InventoryManager::isValidUid(const std::string& uid) {
    if (uid.size() != 8 && uid.size() != 14 && uid.size() != 20)
        return false;

    return uid.find_first_not_of("0123456789ABCDEF") == std::string::npos;
}

int InventoryManager::findSlotByUid(const std::string& uid) const {
    if (uid.empty())
        return -1;

    for (const Spice& spice : spices) {
        if (spice.getUid() == uid)
            return spice.getSlot();
    }

    return -1;
}

std::string InventoryManager::getSpiceUid(int slot) const {
    for (const Spice& spice : spices) {
        if (spice.getSlot() == slot)
            return spice.getUid();
    }

    return "";
}

bool InventoryManager::assignUid(int slot, const std::string& uid) {
    if (!isValidUid(uid))
        return false;

    int existing = findSlotByUid(uid);

    if (existing != -1 && existing != slot)
        return false;

    for (Spice& spice : spices) {
        if (spice.getSlot() == slot) {

            if (!spice.getUid().empty() && spice.getUid() != uid)
                return false;

            spice.setUid(uid);
            return true;
        }
    }

    return false;
}
