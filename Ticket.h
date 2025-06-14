#pragma once
#ifndef TICKET_H
#define TICKET_H
#include <fstream>

class Ticket {
    int movieId;
    int hallId;
    int row;
    int col;

public:
    Ticket();
    Ticket(int movieId, int hallId, int row, int col);
    void serialize(std::ofstream&) const;
    void deserialize(std::ifstream&);

    int getMovieId() const;
    int getHallId() const;
    int getRow() const;
    int getCol() const;

    void print() const;

    Ticket* clone() const;
};

#endif