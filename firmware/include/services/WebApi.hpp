#pragma once

#include <string>
#include "domain/CommandResult.hpp"

using CommandHandler = CommandResult (*)(
    const std::string&, bool
);

bool startWebApi(CommandHandler handler);

void pollWebApi();