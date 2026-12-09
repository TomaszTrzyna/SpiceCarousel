#pragma once
#include <string>
#include <vector>
#include "domain/Spice.hpp"

class InventoryManager {
private:
    std::vector<Spice> spices;
    static bool isValidName(const std::string& name);
    static bool equalsIgnoreCase(const std::string& first,const std::string& second);
    static bool isValidUid(const std::string& uid);

public:
    static constexpr int MAX_SLOTS = 16;
    bool addSpice(int slot, const std::string& name, const std::string& uid = "");
    int findSlotByName(const std::string& name) const;
    int getCount() const;
    bool isSlotOccupied(int slot) const;
    bool removeSpice(int slot);
    bool renameSpice(int slot, const std::string& newName);
    std::string getSpiceName(int slot) const;
    void clearInventory();
    int findSlotByUid(const std::string& uid) const;
    std::string getSpiceUid(int slot) const;
    bool assignUid(int slot, const std::string& uid);
};