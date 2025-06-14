#pragma once
#ifndef MOVIE_FACTORY_H
#define MOVIE_FACTORY_H

#include "Movie.h"

class MovieFactory {
public:
    static Movie* createMovieFromSerialized(std::ifstream& in);
};

#endif