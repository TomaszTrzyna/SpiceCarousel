
#pragma once

#include "domain/LedColor.hpp"

class RgbLed {
private:

    int redPin;
    int greenPin;
    int bluePin;

    bool commonAnode;

    LedColor currentColor = LedColor::Off;

    void writeChannel(int pin, bool enabled);

public:

    RgbLed(
        int redPin,
        int greenPin,
        int bluePin,
        bool commonAnode = false
    );

    void begin();

    void setColor(LedColor color);

    void off();

    LedColor getColor() const;
};
