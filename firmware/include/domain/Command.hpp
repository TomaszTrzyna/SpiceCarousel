#pragma once
#include <string>

enum class CommandType {
    Unknown,
    Select,
    Add,
    Remove,
    Rename,
    List,
    Home,
    GoTo,
    Done,
    Status,
    Help,
    Bind,
    GoTo
};

enum class CommandError {
    None,
    EmptyCommand,
    UnknownCommand,
    InvalidFormat,
    MissingArgument,
    UnexpectedArgument,
    InvalidSlot,
    InvalidName
};

struct Command
{
    CommandType type = CommandType::Unknown;
    CommandError error = CommandError::None;

    int slot = 0;
    std::string name;

    bool isValid() const
    {
        return type != CommandType::Unknown && error == CommandError::None;
    }
};