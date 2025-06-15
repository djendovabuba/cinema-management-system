#include "BuyTicketCommand.h"
#include "User.h"
#include "Utils.h"
#include <iostream>
#include <sstream>

void BuyTicketCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user) {
        throw std::runtime_error("You must be logged in to buy a ticket.");
    }

    std::string line;
    int movieId, row, col;

    std::cout << "Enter movie ID:\n";
    std::getline(std::cin, line);
    try {
        movieId = std::stoi(line);
        if (movieId < 0) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Invalid movie ID.");
    }

    Movie* movie = system.getMovieById(movieId);
    if (!movie) {
        throw std::invalid_argument("Movie not found.");
    }

    if (Utils::isDateBefore(movie->getDate(), Utils::getCurrentDateStr())) {
        std::cout << "You cannot buy a ticket for a past event.\n";
        return;
    }

    Hall* hall = system.getHallById(movie->getHallId());
    if (!hall) {
        throw std::runtime_error("Hall not found.");
    }

    std::cout << "Enter row number:\n";
    std::getline(std::cin, line);
    try {
        row = std::stoi(line);
        row--;
    }
    catch (...) {
        throw std::invalid_argument("Invalid row.");
    }

    std::cout << "Enter column number:\n";
    std::getline(std::cin, line);
    try {
        col = std::stoi(line);
        col--;
    }
    catch (...) {
        throw std::invalid_argument("Invalid column.");
    }

    if (row < 0 || row >= hall->getRows() || col < 0 || col >= hall->getCols()) {
        throw std::invalid_argument("Invalid seat coordinates.");
    }

    if (!hall->isSeatAvailable(row, col)) {
        throw std::runtime_error("Seat is already taken.");
    }

    double price = movie->getPrice();
    if (!user->spend(price)) {
        throw std::runtime_error("Insufficient balance.");
    }

    Ticket* ticket = new Ticket(movieId, hall->getId(), row, col);
    user->addTicket(ticket);
    hall->takeSeat(row, col);
    user->addWatched(movie);

    std::cout << "Ticket bought successfully.\n";
}