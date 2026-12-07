
#pragma once

#include <cstdint>

enum class PickupState {
    Unknown,
    Absent,
    Present
};

enum class PickupEvent {
    None,
    Removed,
    Returned
};

class PickupDetector {
private:

    static constexpr std::uint32_t
        DEBOUNCE_MS = 50;

    bool sampled = false;
    bool candidatePresent = false;

    std::uint32_t candidateSince = 0;

    PickupState state = PickupState::Unknown;

public:

    PickupEvent update(
        bool rawPresent,
        std::uint32_t now
    );

    PickupState getState() const;

    void reset();
};
