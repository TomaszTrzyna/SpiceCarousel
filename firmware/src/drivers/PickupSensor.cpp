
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
git add firmware/include/drivers/PickupSensor.hpp
git add firmware/src/drivers/PickupSensor.cpp

git commit -m "Poprawienie podziału klasy PickupSensor na pliki HPP i CPP"