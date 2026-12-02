#pragma once

#include <string>
#include <cstdint>
#include <cstddef>

namespace RfidUid {
    std::string format(
        const std::uint8_t*bytes,
        std::size_t length
    );
}