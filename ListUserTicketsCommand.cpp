#include "ListUserTicketsCommand.h"
#include "User.h"
#include "Utils.h"
#include "CinemaSystem.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void ListUserTicketsCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* admin = system.getCurrentUser();
    if (!admin || !admin->isAdmin()) {
        throw std::runtime_error("Only admins can view user tickets.");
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

   // user->listTickets();
    int ticketCount = user->getTicketCount();
    for (int i = 0; i < ticketCount; ++i) {
        const Ticket& ticket = user->getTicketAt(i);
        Movie* movie = system.getMovieById(ticket.getMovieId());

        ticket.print();

        if (Utils::isDateBefore(movie->getDate(), Utils::getCurrentDateStr())) {
            std::cout << "Status: Past event\n";
        }
        else {
            std::cout << "Status: Upcoming\n";
        }

        std::cout << std::endl;
    }
}