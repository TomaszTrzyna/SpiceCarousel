
#include "core/AccessCycle.hpp"

AccessState AccessCycle::getState() const {
    return state;
}

int AccessCycle::getSlot() const {
    return slot;
}

void AccessCycle::startPickup(int selectedSlot) {
    slot = selectedSlot;
    state = AccessState::WaitingRemoval;
}

void AccessCycle::startService(int selectedSlot) {
    slot = selectedSlot;
    state = AccessState::Service;
}

void AccessCycle::reset() {
    state = AccessState::Idle;
    slot = 0;
}

void AccessCycle::fail() {
    state = AccessState::Fault;
    slot = 0;
}

void AccessCycle::observe(
    PickupState presence,
    bool uidMatches
) {
    if (state == AccessState::WaitingRemoval &&
        presence == PickupState::Absent) {

        state = AccessState::WaitingReturn;

    } else if (state == AccessState::WaitingReturn &&
               presence == PickupState::Present &&
               uidMatches) {

        reset();
    }
}

bool AccessCycle::allows(
    CommandType type,
    int requestedSlot,
    bool local
) const {
    // Polecenia odczytowe sa zawsze dostepne.
    if (type == CommandType::List ||
        type == CommandType::Status ||
        type == CommandType::Help)
        return true;

    switch (state) {

        case AccessState::Idle:
            return type == CommandType::Select ||
                   type == CommandType::GoTo ||
                   type == CommandType::Home ||
                   type == CommandType::Rename;

        case AccessState::Service:

            if (type == CommandType::Done)
                return true;

            return requestedSlot == slot &&
                   (type == CommandType::Add ||
                    type == CommandType::Bind ||
                    type == CommandType::Remove ||
                    type == CommandType::Rename);

        case AccessState::Fault:
            // Odzyskiwanie tylko przez lokalny Serial.
            return local && type == CommandType::Home;

        default:
            return false;
    }
}

const char* AccessCycle::getStateName() const {
    switch (state) {
        case AccessState::Idle:
            return "IDLE";

        case AccessState::WaitingRemoval:
            return "WAITING_REMOVAL";

        case AccessState::WaitingReturn:
            return "WAITING_RETURN";

        case AccessState::Service:
            return "SERVICE";

        default:
            return "FAULT";
    }
}
