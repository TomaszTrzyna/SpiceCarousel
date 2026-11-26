#pragma once

#include "hardware/StepperMotor.hpp"
#include "hardware/LimitSwitch.hpp"

class CarouselController {

    private:
    StepperMotor& motor;
    LimitSwitch& homeSwitch;

    static constexpr int SLOT_COUNT = 16;

    static constexpr int MOTOR_STEPS = 200;
    static constexpr int MICROSTEPS = 16;
    static constexpr int GEAR_RATIO = 1;

    static constexpr int STEPS_PER_REV = MOTOR_STEPS*GEAR_RATIO*MICROSTEPS;
    static constexpr int STEPS_PER_SLOT = STEPS_PER_REV/SLOT_COUNT;
    static constexpr int MAX_HOME_STEP = STEPS_PER_REV+STEPS_PER_SLOT;
    static constexpr int MAX_RELEASE_STEP = STEPS_PER_SLOT;
    static_assert(STEPS_PER_REV % SLOT_COUNT == 0,
                 "Niecalkowita liczba impulsow na miejsce");

    int currentSlot = 0;

    bool isHomeStable(bool pressed) const;

public:

    CarouselController(StepperMotor& motorRef, LimitSwitch& switchRef);

    void begin();

    bool home();

    bool moveToSlot(int targetSlot);

    bool moveToNextSlot();

    bool moveToPreviousSlot();

    int getCurrentSlot() const;

    bool isHomed() const;

    void release();


};