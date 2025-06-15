#include "UpdateMovieHaulCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Movie.h"
#include "Utils.h"
#include "Hall.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void UpdateMovieHaulCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user || !user->isAdmin()) {
        throw std::runtime_error("Only admins can update movie halls.");
    }
    std::string line;
    int movieId, newHallId;

    std::cout << "Enter movie ID:\n";
    std::getline(std::cin, line);
    try {
        movieId = std::stoi(line);
        if (movieId < 0) throw std::invalid_argument("Movie ID must be non-negative.");
    }
    catch (...) {
        throw std::invalid_argument("Invalid movie ID.");
    }

    std::cout << "Enter new hall ID:\n";
    std::getline(std::cin, line);
    try {
        newHallId = std::stoi(line);
        if (newHallId < 0) throw std::invalid_argument("Hall ID must be non-negative.");
    }
    catch (...) {
        throw std::invalid_argument("Invalid hall ID.");
    }

    Movie* movie = system.getMovieById(movieId);
    if (!movie) {
        throw std::invalid_argument("Movie not found.");
    }

    if (Utils::isDateBefore(movie->getDate(), Utils::getCurrentDateStr())) {
        std::cout << "Cannot update haul. The movie has already been shown.\n";
        return;
    }

    Hall* hall = system.getHallById(newHallId);
    if (!hall) {
        throw std::invalid_argument("Target hall does not exist.");
    }

    movie->setHallId(newHallId);
    std::cout << "Movie moved to hall ID " << newHallId << "\n";
}