#pragma once
#ifndef HALL_H
#define HALL_H
#include <fstream>

class Hall {
    int id;
    int rows;
    int cols;
    bool** seats;

    void allocateSeats();
    void copyFrom(const Hall& other);
    void freeSeats();

public:
    Hall();
    Hall(int id, int rows, int cols);
    Hall(const Hall& other);              // copy constructor
    Hall& operator=(const Hall& other);   // assignment operator
    ~Hall();

   

    int getId() const;
    void setId(int);
    int getRows() const;
    int getCols() const;

    bool isSeatAvailable(int row, int col) const;
    void takeSeat(int row, int col);

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);

    Hall* clone() const;
};

#endif