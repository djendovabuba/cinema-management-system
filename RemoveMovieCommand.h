#pragma once
#ifndef REMOVE_MOVIE_COMMAND_H
#define REMOVE_MOVIE_COMMAND_H

#include "Command.h"

class RemoveMovieCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif