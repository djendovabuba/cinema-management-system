#pragma once
#include "Command.h"
#include "CinemaSystem.h"
#include "IdCounterManager.h"
#include "PointerVector.hpp"
#include "User.h"
#include <sstream>

class ExitCommand : public Command {
  /*  const char* getName() const override { return "exit"; }
    bool requiresLogin() const override { return false; }
    bool requiresAdmin() const override { return false; }

    void execute(std::stringstream& args,
        User*& currentUser,
        CinemaSystem& cinema,
        PointerVector<User>& users,
        IdCounterManager& idManager) override;*/
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};