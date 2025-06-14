#pragma once
#ifndef DOCUMENTARY_MOVIE_H
#define DOCUMENTARY_MOVIE_H

#include "Movie.h"

class DocumentaryMovie : public Movie {
    char* theme;
    bool isBasedOnTrueEvents;

public:
    DocumentaryMovie() ;
    DocumentaryMovie(int id, const char* title, double rating, int duration,
        int year, int hallId, const char* date,
        const char* startTime, const char* endTime,
        const char* theme, bool basedOnTrue);
    DocumentaryMovie(const DocumentaryMovie& other);
    DocumentaryMovie& operator=(const DocumentaryMovie& other);
    ~DocumentaryMovie();

    double getPrice() const override;
    void printInfo() const override;
    void serialize(std::ofstream&) const override;
    void deserialize(std::ifstream&) override;
    Movie* clone() const override { return new DocumentaryMovie(*this); }
};

#endif