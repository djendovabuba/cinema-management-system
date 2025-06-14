#pragma once
#ifndef RATE_MOVIE_COMMAND_H
#define RATE_MOVIE_COMMAND_H

#include "Command.h"

class RateMovieCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif