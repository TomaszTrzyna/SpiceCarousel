#include <Arduino.h>
#include "hardware/LimitSwitch.hpp"
#include "hardware/StepperMotor.hpp"
#include "core/CarouselController.hpp"
LimitSwitch switchA(4);
LimitSwitch switchB(5);
/*/
//test krancówki
void setup() {
    Serial.begin(115200);
    delay(1500);

    switchA.begin();
    switchB.begin();

    Serial.println("==Test krancowek==");

}

void loop() {
    bool stateA = switchA.isPressed();
    bool stateB = switchB.isPressed();

    Serial.print("Krancowka A: ");
    Serial.println(stateA ? "WCISNIETA" : "ZWOLNIONA");

    Serial.print("Krancowa B: ");
    Serial.println(stateB ? "WCISNIETA" : "ZWOLNIONA");

    Serial.println("-----------");

    delay(500);
}
/*/
//test krokowca


#include <Arduino.h>

#include "hardware/StepperMotor.hpp"
#include "hardware/LimitSwitch.hpp"
#include "core/CarouselController.hpp"

// Obiekty sprzetowe
StepperMotor motor(6, 7, 15);

LimitSwitch homeSwitch(4);

CarouselController carousel(motor, homeSwitch);

void printPosition() {

    if (carousel.isHomed()) {

        Serial.print("Aktualna pozycja: ");
        Serial.println(carousel.getCurrentSlot());

    } else {

        Serial.println("Pozycja nieznana");
    }
}

void setup() {

    Serial.begin(115200);

    carousel.begin();

    delay(1500);

    Serial.println("=== SpiceCarousel - Test 3B ===");

    Serial.println("h - bazowanie");
    Serial.println("1-16 - wybor miejsca");
    Serial.println("n - nastepne miejsce");
    Serial.println("b - poprzednie miejsce");
    Serial.println("p - aktualna pozycja");
    Serial.println("s - stan krancowki");
    Serial.println("x - wylaczenie napedu");
}

void loop() {

    if (Serial.available() == 0) {
        return;
    }

    String command = Serial.readStringUntil('\n');
    command.trim();

    // BAZOWANIE
    if (command == "h") {

        Serial.println("Rozpoczynam bazowanie");

        if (carousel.home()) {

            Serial.println("Bazowanie: OK");

        } else {

            Serial.println("Blad bazowania");
        }

        printPosition();
    }

    // AKTUALNA POZYCJA
    else if (command == "p") {

        printPosition();
    }

    // NASTEPNЕ MIEJSCE
    else if (command == "n") {

        if (carousel.moveToNextSlot()) {

            Serial.println("Przejscie do nastepnego miejsca OK");

        } else {

            Serial.println("Nie mozna przejsc do nastepnego miejsca");
        }

        printPosition();
    }

    // POPRZEDNIE MIEJSCE
    else if (command == "b") {

        if (carousel.moveToPreviousSlot()) {

            Serial.println("Przejscie do poprzedniego miejsca OK");

        } else {

            Serial.println("Nie mozna przejsc do poprzedniego miejsca");
        }

        printPosition();
    }

    // STAN KRANCOWKI
    else if (command == "s") {

        Serial.println(
            homeSwitch.isPressed()
            ? "Krancowka WCISNIETA"
            : "Krancowka ZWOLNIONA");
    }

    // WYLACZENIE NAPEDU
    else if (command == "x") {

        carousel.release();

        Serial.println("Naped wylaczony");
    }

    // WYBOR KONKRETNEGO MIEJSCA 1-16
    else {

        bool valid = command.length() > 0 &&
                     command.length() <= 2;

        for (unsigned int i = 0;
             i < command.length(); i++) {

            if (!isDigit(command[i])) {
                valid = false;
                break;
            }
        }

        if (!valid) {

            Serial.println("Nieznana komenda");
            return;
        }

        int slot = command.toInt();

        if (carousel.moveToSlot(slot)) {

            Serial.println("Ruch zakonczony");

        } else {

            Serial.println("Nie mozna wykonac ruchu");
        }

        printPosition();
    }
}


/*/StepperMotor motor(6, 7, 15);

void setup() {
    Serial.begin(115200);
    delay(1500);

    motor.begin();

    Serial.println("=== Test silnika ===");
    Serial.println("p - ruch w przod");
    Serial.println("l - ruch w tyl");
}

void loop() {

    if (Serial.available() > 0) {

        char command = Serial.read();

        if (command == 'p') {

            motor.enable();
            motor.moveSteps(20, true);
            motor.disable();

            Serial.println("Wykonano 20 krokow w przod");
        }

        if (command == 'l') {

            motor.enable();
            motor.moveSteps(20, false);
            motor.disable();

            Serial.println("Wykonano 20 krokow w tyl");
        }
    }
}
/*/