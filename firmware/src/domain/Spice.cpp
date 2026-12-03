#include "domain/Spice.hpp"

Spice::Spice(int slotNumber, const std::string& spiceName)
    : slot(slotNumber), name(spiceName) {
}

int Spice::getSlot() const {
    return slot;
}

const std::string& Spice::getName() const {
    return name;
}

void Spice::setName(const std::string& newName) {
    name = newName;
}
