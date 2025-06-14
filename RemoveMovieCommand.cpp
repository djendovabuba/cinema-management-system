#include "RemoveMovieCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Movie.h"
#include "Ticket.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void RemoveMovieCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user || !user->isAdmin()) {
        throw std::runtime_error("Only admins can remove movies.");
    }
    std::cout << "Enter movie ID to remove:\n";
    std::string line;
    std::getline(std::cin, line);

    int movieId;
    try {
        movieId = std::stoi(line);
        if (movieId < 0) throw std::invalid_argument("Movie ID must be non-negative.");
    }
    catch (...) {
        throw std::invalid_argument("Invalid movie ID.");
    }

    Movie* movie = system.getMovieById(movieId);
    if (!movie) {
        throw std::invalid_argument("Movie not found.");
    }

    for (int i = 0; i < system.getUserCount(); ++i) {
        User* u = system.getUserAt(i);
        for (int t = 0; t < u->getTicketCount(); ++t) {
            const Ticket& ticket = u->getTicketAt(t);
            if (ticket.getMovieId() == movieId) {
                u->deposit(movie->getPrice());
            }
        }
    }

    system.removeMovieById(movieId);
    std::cout << "Movie removed.\n";
}