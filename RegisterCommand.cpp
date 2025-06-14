#include "RegisterCommand.h"
#include "UserInputUtil.h"
#include "User.h"
#include "CinemaSystem.h"
#include "Constants.h"
#include "IdCounterManager.h"
#include <cstring>
#include <stdexcept>

void RegisterCommand::execute(std::stringstream& args, CinemaSystem& system) {
    std::cout << "Enter username:\n";
    std::string userline, passline;
    std::getline(std::cin, userline);
    std::stringstream userStream(userline);
    const char* username = UserInputUtil::getWord(userStream, 32);

    std::cout << "Enter password:\n";
    std::getline(std::cin, passline);
    std::stringstream passStream(passline);
    const char* password = UserInputUtil::getWord(passStream, 32); 

    try {
        system.getUserByName(username);
        throw std::invalid_argument("User already exists.");
    }
    catch (const std::out_of_range&) {
       
    }

    User* user = new User(username, password, Constants::USER_REGISTER_START_BALANCE, false);
    system.addUser(user);
    std::cout << "User registered successfully.\n";
}