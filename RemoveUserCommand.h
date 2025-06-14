#pragma once
#ifndef REMOVE_USER_COMMAND_H
#define REMOVE_USER_COMMAND_H

#include "Command.h"

class RemoveUserCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif