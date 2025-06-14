#pragma once
#ifndef LOGIN_COMMAND_H
#define LOGIN_COMMAND_H

#include "Command.h"

class LoginCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif
