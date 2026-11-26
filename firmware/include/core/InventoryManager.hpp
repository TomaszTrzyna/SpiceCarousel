#pragma once
#include <Arduino.h>
#include <vector>
#include "domain/Spice.hpp"

class InventoryManager {
private:
    std::vector<Spice> spices;
    static bool isValidName(const String& name);

public:
    static constexpr int MAX_SLOTS = 16;
    bool addSpice(int slot, const String& name);
    int findSlotByName(const String& name) const;
    int getCount() const;
    bool isSlotOccupied(int slot) const;
    bool removeSpice(int slot);
    bool renameSpice(int slot, const String& newName);
    String getSpiceName(int slot) const;
    void clearInventory();
};