#pragma once
#ifndef CLOSE_HAUL_COMMAND_H
#define CLOSE_HAUL_COMMAND_H

#include "Command.h"

class CloseHaulCommand : public Command {
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif