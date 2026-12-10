#pragma once
#include <string>

class Spice {
private:
    int slot;
    std::string name;
    std::string uid;
public:
    Spice(int slotNumber, const std::string& spiceName, const std::string& spiceUid = "");

    int getSlot() const;
    const std::string& getName() const;
    const std::string& getUid() const;
    void setName(const std::string& newName);
    void setUid(const std::string& newUid);
};