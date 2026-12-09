#pragma once
#include <string>
#include "core/InventoryManager.hpp"

class InventoryCodec {
public:
    static std::string encode(const InventoryManager& inventory);
    static bool decode(const std::string& data, InventoryManager& inventory);
};