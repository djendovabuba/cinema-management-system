#include "Ticket.h"
#include <iostream>
#include <sstream>
#include <fstream>

Ticket::Ticket() :movieId(-1), hallId(-1), row(-1), col(-1) {}

Ticket::Ticket(int movieId, int hallId, int row, int col)
    : movieId(movieId), hallId(hallId), row(row), col(col) {
    if (movieId < 0 || hallId < 0 || row < 0 || col < 0)
        throw std::invalid_argument("Invalid ticket data: negative values.");
}

int Ticket::getMovieId() const { return movieId; }
int Ticket::getHallId() const { return hallId; }
int Ticket::getRow() const { return row; }
int Ticket::getCol() const { return col; }

void Ticket::print() const {
    std::cout << "Movie ID: " << getMovieId()
        << ", Hall ID: " << getHallId()
        << ", Seat: (" << getRow() << ", " << getCol() << ")\n";
}

void Ticket::serialize(std::ofstream& out) const {
    out.write((const char*)&movieId, sizeof(movieId));
    out.write((const char*)&hallId, sizeof(hallId));
    out.write((const char*)&row, sizeof(row));
    out.write((const char*)&col, sizeof(col));
}

void Ticket::deserialize(std::ifstream& in) {
    if (!in.read((char*)&movieId, sizeof(movieId))) throw std::runtime_error("Failed to read movieId");
    if (!in.read((char*)&hallId, sizeof(hallId))) throw std::runtime_error("Failed to read hallId");
    if (!in.read((char*)&row, sizeof(row))) throw std::runtime_error("Failed to read row");
    if (!in.read((char*)&col, sizeof(col))) throw std::runtime_error("Failed to read col");

    if (movieId < 0 || hallId < 0 || row < 0 || col < 0)
        throw std::invalid_argument("Invalid data read from file for Ticket.");
}

Ticket* Ticket::clone() const {
    return new Ticket(*this);
}