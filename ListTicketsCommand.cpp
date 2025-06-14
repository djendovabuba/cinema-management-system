#include "ListTicketsCommand.h"
#include "User.h"
#include <sstream>
#include <stdexcept>

void ListTicketsCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user) {
        throw std::runtime_error("You must be logged in to view tickets.");
    }

    user->listTickets();
}