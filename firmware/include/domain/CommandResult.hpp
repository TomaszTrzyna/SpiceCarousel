#pragma once
#include <string>

enum class ExecutionCode {
    Success,
    InvalidCommand,
    InvalidOperation,
    NotFound,
    NotHomed,
    MotionFailed,
    RfidReadFailed,
    RfidMismatch,
    MissingUid,
    DuplicateUid,
    StorageFailed,
    Busy
};

struct CommandResult {
    ExecutionCode code;
    std::string message;
    int slot;

    bool ok() const {
        return code == ExecutionCode::Success;
    }
};