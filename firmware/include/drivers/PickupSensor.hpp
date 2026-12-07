
#pragma once

#include "hardware/LimitSwitch.hpp"
#include "core/PickupDetector.hpp"

class PickupSensor {
private:

    LimitSwitch& limitSwitch;

    PickupDetector detector;

public:

    explicit PickupSensor(
        LimitSwitch& limitSwitch
    );

    void begin();

    PickupEvent update();

    PickupState getState() const;

    void reset();
};


