#pragma once
#ifndef LIST_USERS_COMMAND_H
#define LIST_USERS_COMMAND_H

#include "Command.h"

class ListUsersCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif