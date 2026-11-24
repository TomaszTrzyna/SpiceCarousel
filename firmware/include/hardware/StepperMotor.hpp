
#pragma once
#include <Arduino.h>

class StepperMotor {
    private:
    uint8_t stepPin;
    uint8_t dirPin;
    uint8_t enablePin;
    unsigned int stepDelayUs = 2500;

    public:

    StepperMotor(uint8_t step, uint8_t dir, uint8_t enable);

    void begin();
    void enable();
    void disable();

    void moveSteps(int steps, bool forward);
    void setStepDelay(unsigned int delay);

};