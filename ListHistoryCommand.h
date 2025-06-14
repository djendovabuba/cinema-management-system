#pragma once
#ifndef LIST_HISTORY_COMMAND_H
#define LIST_HISTORY_COMMAND_H

#include "Command.h"

class ListHistoryCommand : public Command {
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif