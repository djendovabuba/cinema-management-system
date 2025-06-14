#pragma once
#ifndef MOVIE_H
#define MOVIE_H

#include <iostream>
#include <fstream>

class Movie {
protected:
    int id;
    char* title;
    double rating;
    int duration;
    int year;
    int hallId;
    char* date;
    char* startTime;
    char* endTime;
    void free();
    void copyFrom(const Movie& other);

protected:
    void serializeCommon(std::ofstream&) const;
    void deserializeCommon(std::ifstream&);

public:
    Movie();
    Movie(int id, const char* title, double rating, int duration, int year,
        int hallId, const char* date, const char* startTime, const char* endTime);
    Movie(const Movie& other);
    Movie& operator=(const Movie& other);
    virtual ~Movie() ;

    int getId() const;
    void setId(int);
    const char* getTitle() const;
    void setTitle(const char*);
    int getHallId() const;
    void setHallId(int hallId);
    const char* getDate() const;
    const char* getStartTime() const;
    const char* getEndTime() const;

    virtual double getPrice() const = 0;
    virtual void printInfo() const = 0;
    virtual void serialize(std::ofstream&) const = 0;
    virtual void deserialize(std::ifstream&) = 0;
    virtual Movie* clone() const = 0;
};

#endif