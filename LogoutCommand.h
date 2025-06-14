#pragma once
#ifndef LOGOUT_COMMAND_H
#define LOGOUT_COMMAND_H

#include "Command.h"

class LogoutCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif