#include "core/CarouselController.hpp"


CarouselController::CarouselController(StepperMotor &motorRef, LimitSwitch &switchRef):
motor(motorRef), homeSwitch(switchRef){}

void CarouselController::begin() {

    motor.begin();
    homeSwitch.begin();

    currentSlot = 0;
}

int CarouselController::getCurrentSlot()const {
    return currentSlot;
}

bool CarouselController::isHomed() const {
    return currentSlot != 0;
}

void CarouselController::release() {

    motor.disable();
    currentSlot = 0;
}

bool CarouselController::isHomeStable(bool pressed) const {

    if (homeSwitch.isPressed() != pressed) {
        return false;
    }

    delay(5);

    return homeSwitch.isPressed() = pressed;
}

bool CarouselController::home() {

    currentSlot = 0;

    motor.enable();
    delay(10);

    int steps = 10;

    while (!isHomeStable(false) && steps < MAX_RELEASE_STEP) {

        motor.moveSteps(1, false);
        steps++;
        delay(1);
    }

    if (!isHomeStable(false)) {

        release();
        return false;
    }

    steps = 0;

    while (!isHomeStable(true) &&
           steps < MAX_HOME_STEPS) {

        motor.moveSteps(1, true);

        steps++;
        delay(1);
           }

    if (!isHomeStable(true)) {
        release();
        return false;
    }


    currentSlot = 1;

    return true;
}


bool CarouselController::moveToSlot(int targetSlot) {


    if (!isHomed()) {
        return false;
    }


    if (targetSlot < 1 || targetSlot > SLOT_COUNT) {
        return false;
    }

    int difference = targetSlot - currentSlot;


    if (difference > SLOT_COUNT / 2) {
        difference -= SLOT_COUNT;
    }

    if (difference < -SLOT_COUNT / 2) {
        difference += SLOT_COUNT;
    }


    if (difference == 0) {
        return true;
    }


    bool forward = difference > 0;

    int steps = abs(difference) * STEPS_PER_SLOT;

    motor.moveSteps(steps, forward);


    currentSlot = targetSlot;

    return true;
}

bool CarouselController::moveToNextSlot() {


    if (!isHomed()) {
        return false;
    }

    int nextSlot = currentSlot + 1;

    if (nextSlot > SLOT_COUNT) {
        nextSlot = 1;
    }

    return moveToSlot(nextSlot);
}


bool CarouselController::moveToPreviousSlot() {


    if (!isHomed()) {
        return false;
    }


    int previousSlot = currentSlot - 1;

    if (previousSlot < 1) {
        previousSlot = SLOT_COUNT;
    }

    return moveToSlot(previousSlot);
}
