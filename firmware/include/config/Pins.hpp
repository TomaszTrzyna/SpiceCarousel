#pragma once

namespace Pins {

    constexpr int MOTOR_STEP = 5;
    constexpr int MOTOR_DIR = 6;
    constexpr int MOTOR_EN = 7;

    constexpr int HOME_SWITCH = 4;
    constexpr int SECOND_SWITCH = 8;

    constexpr int RFID_MOSI = 11;
    constexpr int RFID_MISO = 13;
    constexpr int RFID_SCK = 12;

    constexpr int RFID_1_CS = 10;
    constexpr int RFID_1_RST = 14;

    constexpr int RFID_2_CS = 9;
    constexpr int RFID_2_RST = 15;

    constexpr int LED_1_R = 16;
    constexpr int LED_1_G = 17;
    constexpr int LED_1_B = 18;

    constexpr int LED_2_R = 1;
    constexpr int LED_2_G = 2;
    constexpr int LED_2_B = 21;

    constexpr bool LED_1_COMMON_ANODE = false;
    constexpr bool LED_2_COMMON_ANODE = false;

    constexpr bool PICKUP_SWITCH = SECOND_SWITCH;


}