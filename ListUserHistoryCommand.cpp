#include "ListUserHistoryCommand.h"
#include "User.h"
#include "CinemaSystem.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void ListUserHistoryCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* admin = system.getCurrentUser();
    if (!admin || !admin->isAdmin()) {
        throw std::runtime_error("Only admins can view user history.");
    }

    std::string username;
    std::cout << "Enter username:\n";
    std::getline(std::cin, username);
    if (username.empty()) {
        throw std::invalid_argument("Username cannot be empty.");
    }

    User* user = system.getUserByName(username.c_str());
    if (!user) {
        throw std::runtime_error("User not found.");
    }

    user->listWatched();
}