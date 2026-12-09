#include "core/CommandExecutor.hpp"

CommandExecutor::CommandExecutor(InventoryManager& inventory, CarouselController& carousel, RFIDManager& rfid, StorageService& storage) : inventory(inventory), carousel(carousel), rfid(rfid), storage(storage) {}

CommandResult CommandExecutor::selectSpice(const std::string& name) {
    int slot = inventory.findSlotByName(name);

    if (slot == -1)
        return {ExecutionCode::NotFound,"Nie znaleziono przyprawy", 0};

    std::string expectedUid = inventory.getSpiceUid(slot);

    if (expectedUid.empty())
        return {ExecutionCode::MissingUid,"Brak przypisanego RFID", slot};

    if (carousel.getCurrentSlot() == 0)
        return {ExecutionCode::NotHomed,"Najpierw wykonaj home", slot};

    if (!carousel.moveToSlot(slot))
        return {ExecutionCode::MotionFailed,"Blad ruchu karuzeli", slot};

    std::string actualUid;

    if (!rfid.readUid(RFIDStation::Verification, actualUid))
        return {ExecutionCode::RfidReadFailed,"Nie odczytano RFID", slot};

    if (actualUid != expectedUid)
        return {ExecutionCode::RfidMismatch,"Nieprawidlowy pojemnik", slot};

    return {ExecutionCode::Success,"Wybrano: " + inventory.getSpiceName(slot), slot};
}


CommandResult CommandExecutor::updateInventory(const Command& command) {
    InventoryManager candidate = inventory;
    int slot = command.slot;
    bool success = false;

    if (command.type == CommandType::Add || command.type == CommandType::Bind) {
        if (command.type == CommandType::Add) {
            if (!candidate.addSpice(slot, command.name))
                return {ExecutionCode::InvalidOperation,"Nie mozna dodac przyprawy", slot};
        } else {
            if (!candidate.isSlotOccupied(slot) || !candidate.getSpiceUid(slot).empty())
                return {ExecutionCode::InvalidOperation,"Nie mozna przypisac RFID", slot};
        }

        std::string uid;

        if (!rfid.readUid(RFIDStation::Registration, uid) || uid.empty())
            return {ExecutionCode::RfidReadFailed,"Nie odczytano tagu", slot};

        if (candidate.findSlotByUid(uid) != -1)
            return {ExecutionCode::DuplicateUid,"UID jest juz zajety", slot};

        success = candidate.assignUid(slot, uid);

        } else if (command.type == CommandType::Remove) {

            success = candidate.removeSpice(slot);

        } else if (command.type == CommandType::Rename) {

            success = candidate.renameSpice(slot, command.name);
        }

    if (!success)
        return {ExecutionCode::InvalidOperation,"Operacja niedozwolona", slot};

    if (!storage.saveInventory(candidate))
        return {ExecutionCode::StorageFailed,"Blad zapisu magazynu", slot};

    inventory = candidate;

    return {ExecutionCode::Success,"Zaktualizowano magazyn", slot};
}


CommandResult CommandExecutor::execute(const Command& command) {
    if (!command.isValid())
        return {ExecutionCode::InvalidCommand,"Nieprawidlowe polecenie", 0};

    switch (command.type) {
        case CommandType::Select:
            return selectSpice(command.name);
        case CommandType::Add:
        case CommandType::Bind:
        case CommandType::Remove:
        case CommandType::Rename:
            return updateInventory(command);
        case CommandType::Home:
            if (!carousel.home())
                return {ExecutionCode::MotionFailed,"Blad bazowania", 0};
            return {ExecutionCode::Success,"Zbazowano", carousel.getCurrentSlot()};
        case CommandType::GoTo:
            if (carousel.getCurrentSlot() == 0)
                return {ExecutionCode::NotHomed,"Najpierw wykonaj home", 0};
            if (!carousel.moveToSlot(command.slot))
                return {ExecutionCode::MotionFailed,"Blad ruchu", command.slot};
            return {ExecutionCode::Success,"Ustawiono miejsce", command.slot};
        case CommandType::List: {
            std::string message;
            for (int i = 1; i <= InventoryManager::MAX_SLOTS; i++) {

                message += std::to_string(i) + ": ";

                if (inventory.isSlotOccupied(i)) {
                    message += inventory.getSpiceName(i);
                    message += " [";
                    message += inventory.getSpiceUid(i);
                    message += "]";
                } else {
                    message += "PUSTE";
                }
                message += "\n";
            }
            return {ExecutionCode::Success, message, 0};
        }
        case CommandType::Status:
            return {
                ExecutionCode::Success,"Liczba przypraw: " + std::to_string(inventory.getCount()) + "\nAktualne miejsce (0 = brak bazowania): " + std::to_string(carousel.getCurrentSlot()), carousel.getCurrentSlot()};
        case CommandType::Help:
            return {ExecutionCode::Success,"select <name>\n" "add <slot> <name>\n" "bind <slot>\n" "remove <slot>\n" "rename <slot> <name>\n" "goto <slot>\n" "list\nhome\nstatus\nhelp",0};
        default:
            return {ExecutionCode::InvalidCommand,"Nieznane polecenie", 0};
    }
}
