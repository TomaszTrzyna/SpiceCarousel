
#pragma once

#include "domain/Command.hpp"
#include "core/PickupDetector.hpp"

enum class AccessState {
    Idle,
    WaitingRemoval,
    WaitingReturn,
    Service,
    Fault
};

class AccessCycle {
private:
    AccessState state = AccessState::Idle;
    int slot = 0;

public:
    AccessState getState() const;
    int getSlot() const;

    void startPickup(int selectedSlot);
    void startService(int selectedSlot);

    void observe(PickupState presence,
                 bool uidMatches = false);

    void reset();
    void fail();

    bool allows(CommandType type,
                int requestedSlot,
                bool local = false) const;

    const char* getStateName() const;
};
