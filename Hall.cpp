#include "Hall.h"
#include "Utils.h"
#include <cstring>
#include <fstream>

Hall::Hall() : id(0), rows(0), cols(0), seats(nullptr) {}

Hall::Hall(int id, int rows, int cols)
    : id(id), rows(rows), cols(cols) {
    allocateSeats();
}

void Hall::allocateSeats() {
    seats = new bool* [rows];
    for (int i = 0; i < rows; ++i) {
        seats[i] = new bool[cols];
        for (int j = 0; j < cols; ++j)
            seats[i][j] = true;
    }
}

void Hall::freeSeats() {
    if (!seats) return;
    for (int i = 0; i < rows; ++i)
        delete[] seats[i];
    delete[] seats;
    seats = nullptr;
}

Hall::~Hall() {
    freeSeats();
}

void Hall::copyFrom(const Hall& other) {
    id = other.id;
    rows = other.rows;
    cols = other.cols;
    allocateSeats();
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            seats[i][j] = other.seats[i][j];
}

Hall::Hall(const Hall& other) {
    copyFrom(other);
}

Hall& Hall::operator=(const Hall& other) {
    if (this != &other) {
        freeSeats();
        copyFrom(other);
    }
    return *this;
}

int Hall::getId() const { return id; }
void Hall::setId(int i) { id = i; }

int Hall::getRows() const { return rows; }
int Hall::getCols() const { return cols; }

bool Hall::isSeatAvailable(int row, int col) const {
    return row >= 0 && row < rows && col >= 0 && col < cols && seats[row][col];
}

void Hall::takeSeat(int row, int col) {
    if (!isSeatAvailable(row, col)) {
        throw std::runtime_error("Seat is already taken or invalid.");
    }
    seats[row][col] = false;
}

void Hall::serialize(std::ofstream& out) const {
    out.write((char*)&id, sizeof(id));
    out.write((char*)&rows, sizeof(rows));
    out.write((char*)&cols, sizeof(cols));

    for (int i = 0; i < rows; ++i) {
        out.write((char*)seats[i], sizeof(bool) * cols);
    }
}

void Hall::deserialize(std::ifstream& in) {
    
    if (seats) {
        for (int i = 0; i < rows; ++i)
            delete[] seats[i];
        delete[] seats;
    }

    in.read((char*)&id, sizeof(id));
    in.read((char*)&rows, sizeof(rows));
    in.read((char*)&cols, sizeof(cols));

    
    seats = new bool* [rows];
    for (int i = 0; i < rows; ++i) {
        seats[i] = new bool[cols];
        in.read((char*)seats[i], sizeof(bool) * cols);
    }
}

Hall* Hall::clone() const {
    return new Hall(*this);
}