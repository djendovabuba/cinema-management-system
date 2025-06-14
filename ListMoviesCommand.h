#pragma once
#ifndef LIST_MOVIES_COMMAND_H
#define LIST_MOVIES_COMMAND_H

#include "Command.h"

class ListMoviesCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif