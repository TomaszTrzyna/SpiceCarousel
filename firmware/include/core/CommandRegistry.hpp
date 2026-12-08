#pragma once
#include <string>
#include "domain/Command.hpp"

enum class ArgumentType {
    None,
    Name,
    Slot,
    SlotAndName
};

struct CommandDefinition {
    const char* keyword;
    CommandType type;
    ArgumentType arguments;
};

class CommandRegistry {
public:
    static const CommandDefinition* find(const std::string& keyword);
};
