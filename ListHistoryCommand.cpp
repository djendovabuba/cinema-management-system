#include "ListHistoryCommand.h"
#include "User.h"
#include "CinemaSystem.h"
#include <sstream>
#include <stdexcept>

void ListHistoryCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user) {
        throw std::runtime_error("You must be logged in to view watched movies.");
    }

    user->listWatched();
}
