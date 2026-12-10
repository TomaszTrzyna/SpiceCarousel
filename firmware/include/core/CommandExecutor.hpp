#pragma once
#include "domain/Command.hpp"
#include "domain/CommandResult.hpp"
#include "core/InventoryManager.hpp"
#include "core/CarouselController.hpp"
#include "drivers/RFIDManager.hpp"
#include "services/StorageService.hpp"

class CommandExecutor {
private:
    InventoryManager& inventory;
    CarouselController& carousel;
    RFIDManager& rfid;
    StorageService& storage;

    CommandResult selectSpice(const std::string& name);
    CommandResult updateInventory(const Command& command);

public:
    CommandExecutor(InventoryManager& inventory, CarouselController& carousel, RFIDManager& rfid, StorageService& storage);
    CommandResult execute(const Command& command);
};
