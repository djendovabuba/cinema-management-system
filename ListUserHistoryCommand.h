#pragma once
#ifndef LIST_USER_HISTORY_COMMAND_H
#define LIST_USER_HISTORY_COMMAND_H

#include "Command.h"

class ListUserHistoryCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif