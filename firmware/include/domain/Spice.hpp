#pragma once
#include <string>

class Spice
{
private:
    int slot;
    std::string name;
public:
    Spice(int slotNumber, const std::string& spiceName);

    int getSlot() const;
    const std::string& getName() const;
    void setName(const std::string& newName);
};