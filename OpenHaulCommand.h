#pragma once
#ifndef OPEN_HAUL_COMMAND_H
#define OPEN_HAUL_COMMAND_H

#include "Command.h"

class OpenHaulCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif