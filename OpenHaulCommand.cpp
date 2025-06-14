#include "OpenHaulCommand.h"
#include "CinemaSystem.h"
#include "User.h"
#include "Hall.h"
#include <sstream>
#include <stdexcept>
#include <iostream>

void OpenHaulCommand::execute(std::stringstream& args, CinemaSystem& system) {
    User* user = system.getCurrentUser();
    if (!user || !user->isAdmin()) {
        throw std::runtime_error("Only admins can open new halls.");
    }
   
    std::string line;
    int rows, cols;

    std::cout << "Enter number of rows (1-30):\n";
    std::getline(std::cin, line);
    try {
        rows = std::stoi(line);
        if (rows <= 0 || rows > 30) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Rows must be a number between 1 and 30.");
    }

    std::cout << "Enter number of columns (1-30):\n";
    std::getline(std::cin, line);
    try {
        cols = std::stoi(line);
        if (cols <= 0 || cols > 30) throw std::invalid_argument("");
    }
    catch (...) {
        throw std::invalid_argument("Columns must be a number between 1 and 30.");
    }

    int id = system.generateHallId();
    Hall* hall = new Hall(id, rows, cols);
    system.addHall(hall);

    std::cout << "New hall opened with ID: " << id << "\n";
}