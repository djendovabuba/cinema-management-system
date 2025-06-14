#pragma once
#ifndef UPDATE_MOVIE_HAUL_COMMAND_H
#define UPDATE_MOVIE_HAUL_COMMAND_H

#include "Command.h"

class UpdateMovieHaulCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif