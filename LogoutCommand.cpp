#include "LogoutCommand.h"
#include "CinemaSystem.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void LogoutCommand::execute(std::stringstream& args, CinemaSystem& system) {
    if (!system.getCurrentUser()) {
       throw std::runtime_error( "No user is currently logged in.");
    }
    system.logout();
    std::cout << "Logged out successfully.\n";
}