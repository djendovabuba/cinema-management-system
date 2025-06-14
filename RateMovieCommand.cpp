#include "RateMovieCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Movie.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void RateMovieCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user) {
        throw std::runtime_error("You must be logged in to rate movies.");
    }

    std::string line;
    int movieId, rating;

    std::cout << "Enter movie ID:\n";
    std::getline(std::cin, line);
    try {
        movieId = std::stoi(line);
        if (movieId < 0) throw std::invalid_argument("Movie ID must be non-negative.");
    }
    catch (...) {
        throw std::invalid_argument("Invalid movie ID.");
    }

    std::cout << "Enter rating (1 to 5):\n";
    std::getline(std::cin, line);
    try {
        rating = std::stoi(line);
        if (rating < 1 || rating > 5) {
            throw std::invalid_argument("Rating must be between 1 and 5.");
        }
    }
    catch (...) {
        throw std::invalid_argument("Invalid rating.");
    }

    Movie* movie = system.getMovieById(movieId);
    if (!movie) {
        throw std::invalid_argument("Movie not found.");
    }

    if (!user->hasWatched(movieId)) {
        throw std::runtime_error("You must watch the movie before rating it.");
    }
    bool alreadyRated = false;
    for (int i = 0; i < user->getRatedMovies().getSize(); ++i) {
        if (user->getRatedMovies()[i].getMovie()->getId() == movieId) {
            alreadyRated = true;
            break;
        }
    }
    user->rateMovie(movie, rating);
    std::cout << (alreadyRated ? "Rating updated.\n" : "Rating saved.\n");

    //std::cout << "Rating saved.\n";
}