#pragma once
#ifndef COMMAND_H
#define COMMAND_H

#include <cstring>
#include "CinemaSystem.h"

class Command {
public:
    virtual void execute(std::stringstream& args, CinemaSystem& system) = 0;
    virtual ~Command() = default;
};

#endif