#pragma once
#ifndef LIST_USER_TICKETS_COMMAND_H
#define LIST_USER_TICKETS_COMMAND_H

#include "Command.h"

class ListUserTicketsCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif