#include <Arduino.h>
#include "hardware/LimitSwitch.hpp"
#include "hardware/StepperMotor.hpp"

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
StepperMotor motor(6, 7, 15);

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