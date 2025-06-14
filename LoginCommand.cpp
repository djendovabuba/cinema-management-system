#include "LoginCommand.h"
#include "UserInputUtil.h"
#include "User.h"
#include "CinemaSystem.h"
#include <cstring>
#include <iostream>

void LoginCommand::execute(std::stringstream& args, CinemaSystem& system) {
    std::cout << "Enter username:\n";
    std::string userline, passline;
    std::getline(std::cin, userline);
    std::stringstream userStream(userline);
    const char* username = UserInputUtil::getWord(userStream, 32);

    std::cout << "Enter password:\n";
    std::getline(std::cin, passline);
    std::stringstream passStream(passline);
    const char* password = UserInputUtil::getWord(passStream, 32);

    User* user = system.getUserByName(username);
    if (!user) {
        throw std::runtime_error("No user with such username.");
    }

    if (std::strcmp(user->getPassword(), password) != 0) {
        throw std::runtime_error("Incorrect password.");
    }

    system.setCurrentUser(user);
    std::cout << "Successfully logged in as " << user->getUsername() << ".\n";
}