#include "ExitCommand.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

void ExitCommand::execute(std::stringstream&,
    CinemaSystem& system) {
    // serialize the whole sistem
    std::ofstream out("cinema.bin", std::ios::binary);
    if (!out)
        throw std::runtime_error("Error writing to cinema.bin");

    system.saveToFile(out);
    out.close();

    std::cout << "Data saved. Exit program...\n";
    exit(0);
}