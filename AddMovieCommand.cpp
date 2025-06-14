#include "AddMovieCommand.h"
#include "Utils.h"
#include "UserInputUtil.h"
#include "ActionMovie.h"
#include "DramaMovie.h"
#include "DocumentaryMovie.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <sstream>

void AddMovieCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user || !user->isAdmin()) {
        throw std::runtime_error("Only admins can add movies.");
    }

    std::string line;
    std::string genre, title, date, start, end;
    float rating;
    int duration, year, hallId;

    std::cout << "Enter genre (Action, Drama, Documentary):\n";
    std::getline(std::cin, genre);

    std::cout << "Enter title:\n";
    std::getline(std::cin, title);

    std::cout << "Enter rating (0.0 - 10.0):\n";
    std::getline(std::cin, line);
    try {
        rating = std::stof(line);
        if (rating < 0.0f || rating > 10.0f) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Invalid rating.");
    }

    std::cout << "Enter duration (minutes):\n";
    std::getline(std::cin, line);
    try {
        duration = std::stoi(line);
        if (duration < 1 || duration > 600) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Invalid duration.");
    }

    std::cout << "Enter year (1888-2100):\n";
    std::getline(std::cin, line);
    try {
        year = std::stoi(line);
        if (year < 1888 || year > 2100) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Invalid year.");
    }

    std::cout << "Enter hall ID:\n";
    std::getline(std::cin, line);
    try {
        hallId = std::stoi(line);
        if (hallId < 0) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Invalid hall ID.");
    }

    if (!system.getHallById(hallId)) {
        throw std::invalid_argument("Hall with given ID does not exist.");
    }

    std::cout << "Enter date:\n";
    std::getline(std::cin, date);
    if (!Utils::isValidDate(date.c_str())) {
        throw std::invalid_argument("Invalid date format or value.");
    }

    //std::cout << "Enter start time:\n";
   // std::getline(std::cin, start);
    std::cout << "Enter start time (HH:MM):\n";
    std::getline(std::cin, start);
    int startHour, startMin;
    size_t colonPos = start.find(':');
    if (colonPos == std::string::npos)
        throw std::invalid_argument("Missing ':' in time.");

    startHour = std::stoi(start.substr(0, colonPos));
    startMin = std::stoi(start.substr(colonPos + 1));

    if (startHour < 0 || startHour > 23 || startMin < 0 || startMin > 59)
        throw std::invalid_argument("Time values out of range.");
   /* if (sscanf(start.c_str(), "%d:%d", &startHour, &startMin) != 2 ||
        startHour < 0 || startHour > 23 || startMin < 0 || startMin > 59) {
        throw std::invalid_argument("Invalid start time format.");
    }*/
    int startTime = startHour * 60 + startMin;

    //std::cout << "Enter end time:\n";
   // std::getline(std::cin, end);
    std::cout << "Enter end time (HH:MM):\n";
    std::getline(std::cin, end);
    int endHour, endMin;
    size_t endColonPos = end.find(':');
    if (endColonPos == std::string::npos)
        throw std::invalid_argument("Missing ':' in time.");

    endHour = std::stoi(end.substr(0, endColonPos));
    endMin = std::stoi(end.substr(endColonPos + 1));

    if (endHour < 0 ||endHour > 23 || endMin < 0 || endMin > 59)
        throw std::invalid_argument("Time values out of range.");
    int endTime = endHour * 60 + endMin;

    if (endTime - startTime != duration) {
        throw std::invalid_argument("Duration does not match start and end time.");
    }

    int id = system.generateMovieId();
    Movie* movie = nullptr;

    if (genre == "Action") {
        std::cout << "Enter intensity (0–20):\n";
        std::getline(std::cin, line);
        int intensity;
        try {
            intensity = std::stoi(line);
            if (intensity < 0 || intensity > 20) throw std::invalid_argument("");
        }
        catch (...) {
            throw std::invalid_argument("Invalid intensity.");
        }

        movie = new ActionMovie(id, title.c_str(), rating, duration, year,
            hallId, date.c_str(), start.c_str(), end.c_str(), intensity);
    }
    else if (genre == "Drama") {
        std::cout << "Is there comedy in the drama? (yes/no):\n";
        std::getline(std::cin, line);
        bool hasComedy = (line == "yes" || line == "true" || line == "1");

        movie = new DramaMovie(id, title.c_str(), rating, duration, year,
            hallId, date.c_str(), start.c_str(), end.c_str(), hasComedy);
    }
    else if (genre == "Documentary") {
        std::string theme;
        bool based;

        std::cout << "Enter theme:\n";
        std::getline(std::cin, theme);

        std::cout << "Is it based on real events? (yes/no):\n";
        std::getline(std::cin, line);
        based = (line == "yes" || line == "true" || line == "1");

        movie = new DocumentaryMovie(id, title.c_str(), rating, duration, year,
            hallId, date.c_str(), start.c_str(), end.c_str(),
            theme.c_str(), based);
    }
    else {
        throw std::invalid_argument("Invalid genre.");
    }

    system.addMovie(movie);
    std::cout << "Movie added successfully. Id = " << movie->getId() << "\n";
}