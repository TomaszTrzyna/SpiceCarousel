#include "core/CommandRouter.hpp"
#include "core/CommandRegistry.hpp"
#include "core/InventoryManager.hpp"
#include <cctype>
std::string CommandRouter::trim(const std::string& text) {
    std::size_t first =text.find_first_not_of(" \t");

    if (first == std::string::npos) {
        return "";
    }

    std::size_t last = text.find_last_not_of(" \t");

    return text.substr(first, last - first + 1);
} //Usuwanie spacji z początku i końca napisu

std::string CommandRouter::toLower(const std::string& text) {
    std::string result = text;

    for (char& character : result) {
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }

    return result;
}//Zamiana komend na małe litery

std::string CommandRouter::takeWord(std::string& text)
{
    text = trim(text);
    std::size_t separator = text.find_first_of(" \t");
    if (separator == std::string::npos)
    {
        std::string word = text;
        text.clear();

        return word;
    }
    std::string word = text.substr(0, separator);
    text = trim(text.substr(separator + 1));
    return word;
} //Wyłuskiwanie kolejnych słów polecenia

bool CommandRouter::parseSlot(const std::string& text, int& slot)
{
    if (text.empty())
    {
        return false;
    }
    int value = 0;
    for (char character : text)
    {
        if (character < '0' || character > '9')
        {
            return false;
        }
        value = value * 10 + (character - '0');
        if (value > InventoryManager::MAX_SLOTS)
        {
            return false;
        }
    }
    if (value < 1)
    {
        return false;
    }
    slot = value;
    return true;
}

bool CommandRouter::isValidName(const std::string& name) {
    if (name.empty() || name.length() > 100) {
        return false;
    }
    if (name.find('\n') != std::string::npos || name.find('\r') != std::string::npos || name.find('\0') != std::string::npos) {
        return false;
    }
    return true;
}

Command CommandRouter::parse(const std::string& input) const
{
    Command result;

    if (input.find('\n') != std::string::npos || input.find('\r') != std::string::npos || input.find('\0') != std::string::npos)
    {
        result.error = CommandError::InvalidFormat;
        return result;
    }

    std::string text = trim(input);

    if (text.empty())
    {
        result.error = CommandError::EmptyCommand;
        return result;
    }

    std::string keyword = toLower(takeWord(text));
    const CommandDefinition* definition = CommandRegistry::find(keyword);

    if (definition == nullptr)
    {
        result.error = CommandError::UnknownCommand;
        return result;
    }

    result.type = definition->type;

    switch (definition->arguments) {
        case ArgumentType::None:
            if (!text.empty()) {
                result.error = CommandError::UnexpectedArgument;
            }
        break;

        case ArgumentType::Name:
            if (text.empty()) {
                result.error = CommandError::MissingArgument;
            }
            else if (!isValidName(text)) {
                result.error = CommandError::InvalidName;
            }
            else {
                result.name = text;
            }
            break;

        case ArgumentType::Slot:
        case ArgumentType::SlotAndName: {
            std::string slotText = takeWord(text);

            if (slotText.empty()) {
                result.error = CommandError::MissingArgument;
                break;
            }

            if (!parseSlot(slotText, result.slot)) {
                result.error = CommandError::InvalidSlot;
                break;
            }

            if (definition->arguments == ArgumentType::Slot) {
                if (!text.empty()) {
                    result.error = CommandError::UnexpectedArgument;
                }
            }
            else {
                if (text.empty()) {
                    result.error = CommandError::MissingArgument;
                }
                else if (!isValidName(text)) {
                    result.error = CommandError::InvalidName;
                }
                else {
                    result.name = text;
                }
            }
            break;
        }
    }
    return result;
}