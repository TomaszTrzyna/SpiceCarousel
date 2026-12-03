#include "domain/RfidUid.hpp"

std::string RfidUid::format(const std::uint8_t *bytes, std::size_t length) {
    if (bytes == nullptr) {
        return "";
    }

    if (length != 4 && length != 7 && length != 10) {
        return "";
    }

    const char hex[] = "0123456789ABCDEF";

    std::string result;
    result.reserve(length*2);

    for (std::size_t i = 0; i < length; ++i) {
        result += hex[bytes[i] >> 4];
        result += hex[bytes[i] & 0x0f];
    }

    return result;
}
