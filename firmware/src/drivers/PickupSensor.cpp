
#include <Arduino.h>

#include "drivers/PickupSensor.hpp"

PickupSensor::PickupSensor(
    LimitSwitch& limitSwitch
)
    : limitSwitch(limitSwitch) {
}

void PickupSensor::begin() {

    limitSwitch.begin();

    detector.reset();
}

PickupEvent PickupSensor::update() {

    bool present = limitSwitch.isPressed();

    return detector.update(
        present,
        static_cast<std::uint32_t>(millis())
    );
}

PickupState PickupSensor::getState() const {

    return detector.getState();
}

void PickupSensor::reset() {

    detector.reset();
}