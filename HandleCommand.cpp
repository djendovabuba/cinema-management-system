#include "HandleCommand.h"
#include "CommandFactory.h"
#include "Command.h"
#include <iostream>
#include <cstring>

void handleCommand(std::stringstream& input, CinemaSystem& system) {
    std::string commandName;
    input >> commandName;
    input.ignore();

    Command* cmd = CommandFactory::createCommand(commandName.c_str());
    if (!cmd) {
        std::cerr << "Invalid command " << commandName << "\n";
        return;
    }

    cmd->execute(input, system);
    delete cmd;
}