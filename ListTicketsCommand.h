#pragma once
#ifndef LIST_TICKETS_COMMAND_H
#define LIST_TICKETS_COMMAND_H

#include "Command.h"

class ListTicketsCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif