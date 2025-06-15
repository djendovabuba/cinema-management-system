#pragma once
#include "Command.h"
#include "CinemaSystem.h"
#include "IdCounterManager.h"
//#include "PointerVector.hpp"
#include "User.h"
#include <sstream>

class ExitCommand : public Command {
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};