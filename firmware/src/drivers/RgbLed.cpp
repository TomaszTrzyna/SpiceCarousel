#include <Arduino.h>
#include "drivers/RgbLed.hpp"

RgbLed::RgbLed(
    int redPin,
    int greenPin,
    int bluePin,
    bool commonAnode
)
    : redPin(redPin),
      greenPin(greenPin),
      bluePin(bluePin),
      commonAnode(commonAnode) {
}

void RgbLed::begin() {

    pinMode(redPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
    pinMode(bluePin, OUTPUT);

    off();
}

void RgbLed::writeChannel(
    int pin,
    bool enabled
) {
    bool output = commonAnode
        ? !enabled
        : enabled;

    digitalWrite(pin, output ? HIGH : LOW);
}

void RgbLed::setColor(LedColor color) {

    RgbChannels channels =
        getRgbChannels(color);

    writeChannel(redPin, channels.red);
    writeChannel(greenPin, channels.green);
    writeChannel(bluePin, channels.blue);

    currentColor = color;
}

void RgbLed::off() {

    setColor(LedColor::Off);
}

LedColor RgbLed::getColor() const {

    return currentColor;
}