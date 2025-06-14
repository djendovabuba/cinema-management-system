#pragma once
#ifndef ADD_MOVIE_COMMAND_H
#define ADD_MOVIE_COMMAND_H

#include "Command.h"

class AddMovieCommand : public Command {
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif