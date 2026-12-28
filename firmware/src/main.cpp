
#include <Arduino.h>
#include <string>
#include "config/Pins.hpp"
#include "hardware/StepperMotor.hpp"
#include "hardware/LimitSwitch.hpp"
#include "drivers/RFIDManager.hpp"
#include "drivers/RgbLed.hpp"
#include "drivers/PickupSensor.hpp"
#include "core/CarouselController.hpp"
#include "core/InventoryManager.hpp"
#include "core/CommandRouter.hpp"
#include "core/CommandExecutor.hpp"
#include "core/AccessCycle.hpp"
#include "services/StorageService.hpp"
#include "services/WebApi.hpp"
#include "core/RecipeManager.hpp"
#include "core/RecipeCommands.hpp"

// =====================================================
// 1. OBIEKTY SPRZETOWE
// =====================================================

StepperMotor motor(Pins::MOTOR_STEP,Pins::MOTOR_DIR,Pins::MOTOR_EN);

LimitSwitch homeSwitch(Pins::HOME_SWITCH);

LimitSwitch pickupSwitch(Pins::PICKUP_SWITCH);

CarouselController carousel(motor,homeSwitch);

PickupSensor pickup(pickupSwitch);

RFIDManager rfid;

StorageService storage;

RgbLed statusLed(Pins::LED_1_R,Pins::LED_1_G,Pins::LED_1_B,Pins::LED_1_COMMON_ANODE);

RgbLed pickupLed(Pins::LED_2_R,Pins::LED_2_G,Pins::LED_2_B,Pins::LED_2_COMMON_ANODE);

// =====================================================
// 2. OBIEKTY LOGIKI
// =====================================================

InventoryManager inventory;

RecipeManager recipeManager;

bool recipesReady = false;

CommandRouter router;

AccessCycle cycle;

CommandExecutor executor(inventory,carousel,rfid,storage);

// =====================================================
// 3. ZMIENNE GLOBALNE
// =====================================================

bool systemReady = false;

bool returnError = false;

bool inventoryReady = false;

unsigned long lastVerification = 0;


// =====================================================
// 4. SYGNALIZACJA LED
// =====================================================

void updateLeds() {
    pickupLed.off();
    if (!systemReady || cycle.getState() == AccessState::Fault || returnError) {
        statusLed.setColor(LedColor::Red);
        return;
    }
    if (cycle.getState() == AccessState::Idle) {
        statusLed.setColor(carousel.getCurrentSlot() > 0 ? LedColor::Green : LedColor::Yellow);
    } else {
        statusLed.setColor(LedColor::Yellow);
    }
    if (cycle.getState() == AccessState::WaitingRemoval && pickup.getState() == PickupState::Present) {
        pickupLed.setColor(LedColor::White);
    }
}

// =====================================================
// 5. WERYFIKACJA POJEMNIKA RFID
// =====================================================

bool verifyCurrentContainer(int slot) {
    std::string expected = inventory.getSpiceUid(slot);
    std::string actual;

    if (expected.empty() || !pickupSwitch.isPressed()) {
        return false;
    }

    bool correct = rfid.readUid(RFIDStation::Verification,actual) && actual == expected;

    return correct && pickupSwitch.isPressed();
}

// =====================================================
// 6. OBSLUGA POBRANIA I ZWROTU POJEMNIKA
// =====================================================

void pollPickup() {
    if (!systemReady)
        return;

    pickup.update();
    PickupState presence = pickup.getState();
    cycle.observe(presence);

    if (cycle.getState() == AccessState::WaitingReturn) {
        if (presence == PickupState::Absent) {
            returnError = false;
        }
        if (presence == PickupState::Present && millis() - lastVerification >= 350) {
            lastVerification = millis();
            bool correct = verifyCurrentContainer(cycle.getSlot());

            returnError = !correct;
            cycle.observe(presence, correct);
        }
    }
    updateLeds();
}

// =====================================================
// 7. ZAKONCZENIE TRYBU SERWISOWEGO
// =====================================================

CommandResult finishService() {
    int slot = cycle.getSlot();
    if (pickup.getState() == PickupState::Unknown) {
        return {ExecutionCode::Busy, "Oczekiwanie na czujnik", slot};
    }
    if (inventory.isSlotOccupied(slot)) {
        if (pickup.getState() != PickupState::Present || !verifyCurrentContainer(slot)) {
            return {ExecutionCode::RfidMismatch,"Umiesc prawidlowy pojemnik",slot};
        }
    } else {
        if (pickup.getState() != PickupState::Absent || pickupSwitch.isPressed()) {
            return {ExecutionCode::InvalidOperation,"Usun pojemnik z pustego miejsca", slot};
        }
    }

    cycle.reset();
    returnError = false;
    updateLeds();

    return {ExecutionCode::Success,"Zakonczono obsluge miejsca",slot};
}

// =====================================================
// 8. WSPOLNA OBSLUGA POLECEN
// =====================================================


CommandResult handleRecipeCommand(const std::string& input) {
    if (!recipesReady)
        return {ExecutionCode::StorageFailed,"Przepisy niedostepne", 0};

    if (input == "recipe check" || input.find("recipe check ") == 0) {

        if (!inventoryReady) {
            return {ExecutionCode::StorageFailed,"Magazyn jest niedostepny.",0};
        }

        std::string name;

        if (input.size() > 13) {
            name = input.substr(13);
        }

        return checkRecipeByName(name,recipeManager,inventory);
    }

    RecipeManager candidate = recipeManager;

    bool changed = false;

    CommandResult result = executeRecipeCommand(input, candidate, changed);

    if (!result.ok() || !changed)
        return result;

    if (candidate.serialize().size() > RecipeManager::MAX_DATA_SIZE)
        return {ExecutionCode::InvalidOperation,"Przekroczono limit pamieci przepisow", 0};

    if (!storage.saveRecipes(candidate))
        return {ExecutionCode::StorageFailed,"Blad zapisu przepisow", 0};

    recipeManager = candidate;
    return result;
}


CommandResult handleCommand(const std::string& input, bool local) {

    if (input.empty() || input.size() > 256 || input.find_first_of("\r\n") != std::string::npos || input.find('\0') != std::string::npos) {
        return {ExecutionCode::InvalidCommand,"Nieprawidlowe polecenie",0};
        }

    pollPickup();

    // Obsluga przepisow niezalezna od RFID.
    if (input == "recipe" ||
        input.compare(0, 7, "recipe ") == 0) {
        return handleRecipeCommand(input);
        }

    Command command = router.parse(input);

    if (!command.isValid()) {
        return {ExecutionCode::InvalidCommand,"Nieprawidlowe polecenie",0};
    }

    // Ograniczony tryb pracy bez gotowego sprzetu.
    if (!systemReady) {
        if (command.type == CommandType::Status) {
            return {ExecutionCode::Success,"System niegotowy\nState: UNKNOWN",0};
        }

        if (command.type == CommandType::List && inventoryReady) {
            return executor.execute(command);
            }

        if (command.type == CommandType::Help) {
            return {ExecutionCode::Success,"status\nlist\nrecipe help",0};
        }

        return {ExecutionCode::InvalidOperation,"System niegotowy",0};
    }

    // Kontrola dostepnosci polecenia.
    if (!cycle.allows(command.type,command.slot,local)) {
        return {ExecutionCode::Busy,"Operacja niedozwolona w aktualnym stanie",cycle.getSlot()};
    }
    // Zakonczenie trybu serwisowego.
    if (command.type == CommandType::Done) {
        return finishService();
    }

    bool movement =command.type == CommandType::Home || command.type == CommandType::GoTo || command.type == CommandType::Select;

    if (movement) {
        statusLed.setColor(LedColor::Blue);
        pickupLed.off();
    }

    // Wykonanie polecenia przez istniejacy executor.
    CommandResult result = executor.execute(command);

    if (movement) {
        // Po obrocie czujnik obserwuje nowe miejsce.
        pickup.reset();
        returnError = false;
        if (result.ok()) {
            if (command.type == CommandType::Select) {
                cycle.startPickup(result.slot);
            } else if (command.type == CommandType::GoTo) {
                cycle.startService(result.slot);
            } else {
                cycle.reset();
            }
        } else if (result.code == ExecutionCode::MotionFailed || result.code == ExecutionCode::RfidMismatch || result.code == ExecutionCode::RfidReadFailed) {
            cycle.fail();
        }
    }
    // Rozszerzenie informacji o stanie urzadzenia.
    if (command.type == CommandType::Status) {
        result.message += "\nState: ";
        result.message += cycle.getStateName();
        result.message += "\nAccessSlot: ";
        result.message += std::to_string(cycle.getSlot());
        result.message += "\nPickup: ";

        if (pickup.getState() == PickupState::Present) {
            result.message += "PRESENT";
        } else if (pickup.getState() == PickupState::Absent) {
            result.message += "ABSENT";
        } else {
            result.message += "UNKNOWN";
        }

        result.message += "\nReturnError: ";
        result.message += returnError ? "YES" : "NO";
    }

    if (command.type == CommandType::Help) {
        result.message += "\ndone";
        result.message += "\nPrzed add/bind/remove wykonaj goto";
        result.message += "\nW stanie FAULT: lokalne home";
        result.message += "\nrecipe help";
    }

    updateLeds();
    return result;
}

// =====================================================
// 9. OBSLUGA SERIAL MONITOR
// =====================================================

void pollSerial() {

    static std::string input;
    static bool overflow = false;

    while (Serial.available() > 0) {
        char c = static_cast<char>(Serial.read());
        if (c == '\n') {
            if (overflow) {
                Serial.println("ERROR: Za dlugie polecenie");
            } else {
                if (!input.empty() && input.back() == '\r') {
                    input.pop_back();
                }

                if (!input.empty()) {
                    CommandResult result = handleCommand(input, true);
                    Serial.print(result.ok() ? "OK: " : "ERROR: ");
                    Serial.println(result.message.c_str()
                    );
                }
            }

            input.clear();
            overflow = false;

        } else if (!overflow) {
            if (input.size() >= 256) {
                overflow = true;
            } else {
                input += c;
            }
        }
    }
}

// =====================================================
// 10. SETUP
// =====================================================

void setup() {

    Serial.begin(115200);
    // Inicjalizacja LED.
    statusLed.begin();
    pickupLed.begin();
    statusLed.setColor(LedColor::Yellow);
    // Inicjalizacja mechaniki.
    carousel.begin();
    pickup.begin();

    // Inicjalizacja pamieci i RFID.
    bool storageOk = storage.loadInventory(inventory);
    bool rfidOk = rfid.begin();

    inventoryReady = storageOk;
    systemReady = storageOk && rfidOk;

    if (!storageOk) {
        Serial.println("ERROR: Pamiec magazynu");
    }

    if (!rfidOk) {
        Serial.println("ERROR: RFID");
    }

    recipesReady = storage.loadRecipes(recipeManager);

    if (!recipesReady) {
        Serial.println("ERROR: Blad odczytu przepisow");
    }

    // Uruchomienie Wi-Fi i serwera HTTP.
    startWebApi(handleCommand);
    updateLeds();
    Serial.println("SPICECAROUSEL");

    Serial.println("Wpisz help");
}


// =====================================================
// 11. GLOWNA PETLA PROGRAMU
// =====================================================

void loop() {
    pollPickup();
    pollSerial();
    pollWebApi();
    delay(1);
}
