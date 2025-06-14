#include "CloseHaulCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Movie.h"
#include "Hall.h"
#include <iostream>
#include <sstream>
#include <cstring>

void CloseHaulCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user || !user->isAdmin()) {
        throw std::runtime_error("Only admins can close halls.");
    }

    std::cout << "Enter hall ID to close:\n";
    std::string line;
    std::getline(std::cin, line);

    int hallId;
    try {
        hallId = std::stoi(line);
        if (hallId < 0) throw std::invalid_argument("Cannot be negative number!");
    }
    catch (...) {
        throw std::invalid_argument("Invalid hall ID.");
    }

    Hall* hall = system.getHallById(hallId);
    if (!hall) {
        throw std::invalid_argument("Hall not found.");
    }

    for (int i = 0; i < system.getMovieCount(); ++i) {
        Movie* m = system.getMovieAt(i);
        if (m->getHallId() == hallId) {
            m->setHallId(-1); 
        }
    }
    system.removeHaul(hallId);

    std::cout << "Hall closed and marked as Unknown in all movies.\n";
}