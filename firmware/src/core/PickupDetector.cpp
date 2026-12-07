
#include "core/PickupDetector.hpp"

PickupEvent PickupDetector::update(
    bool rawPresent,
    std::uint32_t now
) {

    if (!sampled) {

        sampled = true;
        candidatePresent = rawPresent;
        candidateSince = now;

        return PickupEvent::None;
    }

    if (rawPresent != candidatePresent) {

        candidatePresent = rawPresent;
        candidateSince = now;

        return PickupEvent::None;
    }

    if (now - candidateSince < DEBOUNCE_MS) {

        return PickupEvent::None;
    }

    PickupState newState = candidatePresent
        ? PickupState::Present
        : PickupState::Absent;

    if (state == newState) {

        return PickupEvent::None;
    }

    PickupState previousState = state;

    state = newState;

    if (previousState == PickupState::Unknown) {

        return PickupEvent::None;
    }

    if (state == PickupState::Absent) {

        return PickupEvent::Removed;
    }

    return PickupEvent::Returned;
}


PickupState PickupDetector::getState() const {

    return state;
}


void PickupDetector::reset() {

    sampled = false;
    candidatePresent = false;
    candidateSince = 0;

    state = PickupState::Unknown;
}
