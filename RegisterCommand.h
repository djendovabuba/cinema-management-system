#pragma once
#ifndef REGISTER_COMMAND_H
#define REGISTER_COMMAND_H

#include "Command.h"

class RegisterCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif