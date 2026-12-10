#include "core/CommandRegistry.hpp"

const CommandDefinition* CommandRegistry::find(const std::string& keyword) {
    static const CommandDefinition definitions[] = {
        {"select", CommandType::Select,ArgumentType::Name},
        {"pick", CommandType::Select,ArgumentType::Name},
        {"add", CommandType::Add,ArgumentType::SlotAndName},
        {"remove", CommandType::Remove,ArgumentType::Slot},
        {"rename", CommandType::Rename,ArgumentType::SlotAndName},
        {"list", CommandType::List,ArgumentType::None},
        {"home", CommandType::Home,ArgumentType::None},
        {"goto", CommandType::GoTo, ArgumentType::Slot},
        {"done", CommandType::Done, ArgumentType::None},
        {"status", CommandType::Status,ArgumentType::None},
        {"help", CommandType::Help,ArgumentType::None},
        {"bind", CommandType::Bind, ArgumentType::Slot},
        {"goto", CommandType::GoTo, ArgumentType::Slot}
    };

    for (const auto& definition : definitions) {
        if (keyword == definition.keyword) {
            return &definition;
        }
    }
    return nullptr;
}
