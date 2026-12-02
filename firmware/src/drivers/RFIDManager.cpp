#include <Arduino.h>
#include <SPI.h>

#include "drivers/RFIDManager.hpp"
#include "config/Pins.hpp"
#include "domain/RfidUid.hpp"

MFRC522& RFIDManager::getReader(
    RFIDStation station
) {
    if (station == RFIDStation::Verification) {
        return verificationReader;
    }

    return registrationReader;
}

bool RFIDManager::begin() {

    pinMode(Pins::RFID_1_CS, OUTPUT);
    pinMode(Pins::RFID_2_CS, OUTPUT);

    digitalWrite(Pins::RFID_1_CS, HIGH);
    digitalWrite(Pins::RFID_2_CS, HIGH);

    SPI.begin(
        Pins::RFID_SCK,
        Pins::RFID_MISO,
        Pins::RFID_MOSI,
        -1
    );

    verificationReader.PCD_Init(
        Pins::RFID_1_CS,
        Pins::RFID_1_RST
    );

    delay(10);

    verificationVersion =
        verificationReader.PCD_ReadRegister(
            MFRC522::VersionReg
        );

    verificationReader.PCD_AntennaOff();

    registrationReader.PCD_Init(
        Pins::RFID_2_CS,
        Pins::RFID_2_RST
    );

    delay(10);

    registrationVersion =
        registrationReader.PCD_ReadRegister(
            MFRC522::VersionReg
        );

    registrationReader.PCD_AntennaOff();

    return isReady(RFIDStation::Verification) &&
           isReady(RFIDStation::Registration);
}

std::uint8_t RFIDManager::getVersion(
    RFIDStation station
) const {

    if (station == RFIDStation::Verification) {
        return verificationVersion;
    }

    return registrationVersion;
}

bool RFIDManager::isReady(
    RFIDStation station
) const {

    std::uint8_t version = getVersion(station);

    return version != 0x00 &&
           version != 0xFF;
}


bool RFIDManager::readUid(
    RFIDStation station,
    std::string& uid
) {
    uid.clear();

    if (!isReady(station)) {
        return false;
    }

    MFRC522& reader = getReader(station);

    reader.PCD_AntennaOn();

    delay(10);

    if (!reader.PICC_IsNewCardPresent()) {

        reader.PCD_AntennaOff();
        return false;
    }

    if (!reader.PICC_ReadCardSerial()) {

        reader.PCD_AntennaOff();
        return false;
    }

    uid = RfidUid::format(
        reader.uid.uidByte,
        reader.uid.size
    );

    reader.PICC_HaltA();

    reader.PCD_AntennaOff();

    return !uid.empty();
}

bool RFIDManager::verifyUid(
    RFIDStation station,
    const std::string& expectedUid
) {
    std::string actualUid;

    if (!readUid(station, actualUid)) {
        return false;
    }

    return actualUid == expectedUid;
}
