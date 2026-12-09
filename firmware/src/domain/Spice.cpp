#include "domain/Spice.hpp"

Spice::Spice(int slotNumber, const std::string& spiceName, const std::string& spiceUid) : slot(slotNumber), name(spiceName), uid(spiceUid) {}

int Spice::getSlot() const {
    return slot;
}

const std::string& Spice::getName() const {
    return name;
}

const std::string& Spice::getUid() const
{
    return uid;
}

void Spice::setName(const std::string& newName) {
    name = newName;
}

void Spice::setUid(const std::string& newUid)
{
    uid = newUid;
}
