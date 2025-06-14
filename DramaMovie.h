#pragma once
#ifndef DRAMA_MOVIE_H
#define DRAMA_MOVIE_H

#include "Movie.h"

class DramaMovie : public Movie {
    bool hasComedyElements;

public:
    DramaMovie();
    DramaMovie(int id, const char* title, double rating, int duration,
        int year, int hallId, const char* date,
        const char* startTime, const char* endTime,
        bool hasComedy);
    DramaMovie(const DramaMovie& other);
    DramaMovie& operator=(const DramaMovie& other);
    ~DramaMovie();

    double getPrice() const override;
    void printInfo() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
    Movie* clone() const override { return new DramaMovie(*this); }
};

#endif