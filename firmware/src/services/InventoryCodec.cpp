#include "services/InventoryCodec.hpp"

std::string InventoryCodec::encode(const InventoryManager& inventory) {
    std::string data = "SC2\n";

    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        if (inventory.isSlotOccupied(slot)) {
            data += inventory.getSpiceUid(slot);
            data += "|";
            data += inventory.getSpiceName(slot);
        }
        data += "\n";
    }
    return data;
}

bool InventoryCodec::decode(const std::string& data, InventoryManager& inventory) {
    bool oldFormat = data.compare(0, 4, "SC1\n") == 0;

    if (!oldFormat && data.compare(0, 4, "SC2\n") != 0)
        return false;

    InventoryManager loaded;
    std::size_t position = 4;

    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        std::size_t end = data.find('\n', position);
        if (end == std::string::npos)
            return false;

        std::string line = data.substr(position, end - position);

        position = end + 1;

        if (line.empty())
            continue;

        std::string uid;
        std::string name = line;

        if (!oldFormat) {
            std::size_t separator = line.find('|');

            if (separator == std::string::npos)
                return false;

            uid = line.substr(0, separator);
            name = line.substr(separator + 1);
        }

        if (!loaded.addSpice(slot, name, uid))
            return false;
    }

    if (position != data.size())
        return false;

    inventory = loaded;

    return true;
}
