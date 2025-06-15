#pragma once
#ifndef CINEMA_SYSTEM_H
#define CINEMA_SYSTEM_H

#include "PointerVector.h"
#include "Movie.h"
#include "User.h"
#include "Ticket.h"
#include "Hall.h"
#include "IdCounterManager.h"
#include <fstream>


class CinemaSystem {
    PointerVector<Movie> movies;
    PointerVector<User> users;
    PointerVector<Hall> halls;
    PointerVector<Ticket> tickets;

    User* currentUser;
    bool hasUserLoggedIn;

    IdCounterManager idManager;

    void copyFrom(const CinemaSystem& other);
    void free();

  

public:

    CinemaSystem(const CinemaSystem& other);
    CinemaSystem& operator=(const CinemaSystem& other);
    CinemaSystem();
    ~CinemaSystem();

    User* getCurrentUser();
    const User* getCurrentUser() const;
    void setCurrentUser(User* user); 
    void logout();

    
    Movie* getMovieById(int id);
    const Movie* getMovieById(int id) const;
    Hall* getHallById(int id);
    const Hall* getHallById(int id) const;
    User* getUserByName(const char* name);
    const User* getUserByName(const char* name) const;

    int getMovieCount() const;
    Movie* getMovieAt(int index);
    const Movie* getMovieAt(int index) const;
    const PointerVector<Movie>& getAllMovies() const;

    int getUserCount() const;
    User* getUserAt(int index);
    const User* getUserAt(int index) const;

    void addUser(User*);
    void addMovie(Movie*);
    void addHall(Hall*);
    void addTicket(Ticket*);

    void removeMovieById(int id);
    void removeUserByName(const char* name);
    void removeHaul(int id);

    int generateMovieId() const;
    int generateHallId() const;
    IdCounterManager& getIdManager();

    void saveToFile(std::ofstream&) const;
    void loadFromFile(std::ifstream&);

    void run();
};

#endif