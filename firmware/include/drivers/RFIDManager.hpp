#pragma once

#include <MFRC522.h>
#include <string>
#include <cstdint>

enum class RFIDStation {Verification,Registration};

class RFIDManager {
private:
    MFRC522 verificationReader;
    MFRC522 registrationReader;

    std::uint8_t verificationVersion = 0;
    std::uint8_t registrationVersion = 0;

    MFRC522& getReader(RFIDStation station);

public:
    bool begin();

    bool readUid(
        RFIDStation station,
        std::string& uid
    );

    bool verifyUid(
        RFIDStation station,
        const std::string& expectedUid
    );

    bool isReady(RFIDStation station) const;

    std::uint8_t getVersion(
        RFIDStation station
    ) const;
};GER_HPP