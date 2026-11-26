#include "hardware/StepperMotor.hpp"

StepperMotor::StepperMotor(uint8_t step, uint8_t dir, uint8_t enable)
    : stepPin(step), dirPin(dir), enablePin(enable){
}

void StepperMotor::begin() {
    digitalWrite(enablePin, HIGH);
    digitalWrite(dirPin, LOW);
    digitalWrite(stepPin, LOW);

    pinMode(stepPin, OUTPUT);
    pinMode(dirPin, OUTPUT);
    pinMode(enablePin, OUTPUT);

    disable();
}

void StepperMotor::enable() {
    digitalWrite(enablePin, LOW);
}
void StepperMotor::disable() {
    digitalWrite(enablePin, HIGH);
}

void StepperMotor::moveSteps(int steps, bool forward) {

    if (steps <= 0) {
        return;
    }

    digitalWrite(dirPin, forward ? HIGH : LOW);
    delayMicroseconds(20);

    for (int i=0; i<steps; i++) {

        digitalWrite(stepPin, HIGH);
        delayMicroseconds(stepDelayUs);

        digitalWrite(stepPin, LOW);
        delayMicroseconds(stepDelayUs);

        if ((i+1) % 32 == 0) {
            delay(1);
        }
    }
}

void StepperMotor::setStepDelay(unsigned int delayUs) {

    if (delayUs >=  1000) {
        stepDelayUs = delayUs;
    }
}
