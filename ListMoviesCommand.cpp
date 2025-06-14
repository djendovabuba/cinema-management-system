#include "ListMoviesCommand.h"
#include "CinemaSystem.h"
#include "Movie.h"
#include <sstream>
#include <stdexcept>

void ListMoviesCommand::execute(std::stringstream& args, CinemaSystem& system) {
    int count = system.getMovieCount();
    if (count == 0) {
        throw std::runtime_error("There are no movies available.");
    }

    for (int i = 0; i < count; ++i) {
        system.getMovieAt(i)->printInfo();
    }
}