#include <Arduino.h>
#include <string>
#include "config/Pins.hpp"
#include "hardware/StepperMotor.hpp"
#include "hardware/LimitSwitch.hpp"
#include "core/CarouselController.hpp"
#include "core/InventoryManager.hpp"
#include "core/CommandRouter.hpp"
#include "core/CommandExecutor.hpp"
#include "drivers/RFIDManager.hpp"
#include "services/StorageService.hpp"

// Sprzet
StepperMotor motor(Pins::MOTOR_STEP, Pins::MOTOR_DIR, Pins::MOTOR_EN);

LimitSwitch homeSwitch(Pins::HOME_SWITCH);

CarouselController carousel(motor, homeSwitch);

RFIDManager rfid;
StorageService storage;

// Logika
InventoryManager inventory;
CommandRouter router;

CommandExecutor executor(inventory, carousel, rfid, storage);

bool systemReady = false;

CommandResult handleCommand(const std::string& input) {
    if (!systemReady)
        return {ExecutionCode::InvalidOperation,"System niegotowy", 0};
    return executor.execute(router.parse(input));
}

void setup() {
    Serial.begin(115200);

    carousel.begin();

    if (!storage.loadInventory(inventory)) {
        Serial.println("ERROR: Blad odczytu magazynu");
        return;
    }

    if (!rfid.begin())
        Serial.println("WARNING: Problem z RFID");

    systemReady = true;

    Serial.println("SPICECAROUSEL - 6A");
    Serial.println("Wpisz help");
}

void loop() {
    static std::string input;
    static bool overflow = false;

    while (Serial.available() > 0) {

        char c = static_cast<char>(Serial.read());

        if (c == '\n') {

            if (overflow) {
                Serial.println("ERROR: Za dlugie polecenie");
            } else {

                if (!input.empty() && input.back() == '\r')
                    input.pop_back();

                if (!input.empty()) {
                    CommandResult result = handleCommand(input);

                    Serial.print(result.ok() ? "OK: " : "ERROR: ");
                    Serial.println(result.message.c_str());
                }
            }

            input.clear();
            overflow = false;

        } else if (!overflow) {

            if (input.size() >= 256)
                overflow = true;
            else
                input += c;
        }
    }
}
