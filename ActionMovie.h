#pragma once
#ifndef ACTION_MOVIE_H
#define ACTION_MOVIE_H

#include "Movie.h"

class ActionMovie : public Movie {
    int actionIntensity; // 0-20

public:
    ActionMovie();
    ActionMovie(int id, const char* title, double rating, int duration,
        int year, int hallId, const char* date,
        const char* startTime, const char* endTime,
        int intensity);
    ActionMovie(const ActionMovie& other);
    ActionMovie& operator=(const ActionMovie& other);
    ~ActionMovie();

    double getPrice() const override;
    void printInfo() const override;
    void serialize(std::ofstream&) const override;
    void deserialize(std::ifstream&) override;
    Movie* clone() const override { return new ActionMovie(*this); }
};

#endif