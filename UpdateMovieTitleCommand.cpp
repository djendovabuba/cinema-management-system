#include "UpdateMovieTitleCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Movie.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void UpdateMovieTitleCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* current = system.getCurrentUser();
    if (!current || !current->isAdmin()) {
        throw std::runtime_error("Only admins can update movie titles.");
    }

    std::string line;

    std::cout << "Enter movie ID:\n";
    std::getline(std::cin, line);
    int movieId;
    try {
        movieId = std::stoi(line);
        if (movieId < 0) throw std::invalid_argument("Movie ID must be non-negative.");
    }
    catch (...) {
        throw std::invalid_argument("Invalid movie ID.");
    }

    std::cout << "Enter new movie title:\n";
    std::getline(std::cin, line);

    if (line.length() < 2) {
        throw std::invalid_argument("Title must be at least 2 characters long.");
    }

    Movie* movie = system.getMovieById(movieId);
    if (!movie) {
        throw std::invalid_argument("Movie not found.");
    }

    movie->setTitle(line.c_str());
    std::cout << "Title updated successfully.\n";
}