#pragma once
#include <string>
#include "domain/Command.hpp"

class CommandRouter {
private:
    static std::string trim(const std::string& text);
    static std::string toLower(const std::string& text);
    static std::string takeWord(std::string& text);
    static bool parseSlot(const std::string& text,int& slot);
    static bool isValidName(const std::string& name);

public:
    Command parse(const std::string& input) const;
};
