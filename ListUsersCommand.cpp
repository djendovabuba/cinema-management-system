#include "ListUsersCommand.h"
#include "User.h"
#include "CinemaSystem.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void ListUsersCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* admin = system.getCurrentUser();
    if (!admin || !admin->isAdmin()) {
        throw std::runtime_error("Only admins can list users.");
    }

    for (int i = 0; i < system.getUserCount(); ++i) {
        User* u = system.getUserAt(i);
        std::cout << "- " << u->getUsername();
        if (u->isAdmin()) {
            std::cout << " [admin]";
        }
        std::cout << '\n';
    }
}