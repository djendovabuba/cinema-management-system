#pragma once
#ifndef UPDATE_MOVIE_TITLE_COMMAND_H
#define UPDATE_MOVIE_TITLE_COMMAND_H

#include "Command.h"

class UpdateMovieTitleCommand : public Command {
public:
	void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif