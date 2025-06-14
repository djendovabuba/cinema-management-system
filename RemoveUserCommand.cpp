#include "RemoveUserCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void RemoveUserCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* admin = system.getCurrentUser();
    if (!admin || !admin->isAdmin()) {
        throw std::runtime_error("Only admins can remove users.");
    }

    std::cout << "Enter username to remove:\n";
    std::string username;
    std::getline(std::cin, username);

    User* target = system.getUserByName(username.c_str());
    if (!target) {
        throw std::invalid_argument("User not found.");
    }

    if (target == admin) {
        throw std::invalid_argument("You cannot remove yourself.");
    }

    system.removeUserByName(username.c_str());
    std::cout << "User removed.\n";
}