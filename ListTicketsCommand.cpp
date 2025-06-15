#include "ListTicketsCommand.h"
#include "User.h"
#include "Utils.h"
#include <sstream>
#include <stdexcept>

void ListTicketsCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user) {
        throw std::runtime_error("You must be logged in to view tickets.");
    }

    //user->listTickets();
    int ticketCount = user->getTicketCount();
    for (int i = 0; i < ticketCount; ++i) {
        const Ticket& ticket = user->getTicketAt(i);
        Movie* movie = system.getMovieById(ticket.getMovieId());

        ticket.print();

        if (movie && Utils::isDateBefore(movie->getDate(), Utils::getCurrentDateStr())) {
            std::cout << "Status: Past event\n";
        }
        else {
            std::cout << "Status: Upcoming\n";
        }

        std::cout << std::endl;
    }
}