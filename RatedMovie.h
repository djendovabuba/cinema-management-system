#pragma once
#ifndef RATED_MOVIE_H
#define RATED_MOVIE_H

#include "Movie.h"
#include "PointerVector.h"

class RatedMovie {
private:
    const Movie* movie;
    int rating;

    void free();
    void copy(const RatedMovie& other);
public:
    RatedMovie();
    RatedMovie(Movie* movie, int rating);
    ~RatedMovie();
    RatedMovie(const RatedMovie& other);
    RatedMovie& operator=(const RatedMovie& other);

    RatedMovie* clone() const;

    const Movie* getMovie() const;
    int getRating() const;
    void setRating(int newRating);

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in, const PointerVector<Movie>& movies);

};

#endif