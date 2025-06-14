#pragma once
#ifndef USER_H
#define USER_H
#include<fstream>

#include "Ticket.h"
#include "PointerVector.h"
#include "Movie.h"
#include "RatedMovie.h"

class CinemaSystem;

class User {
    char* username;
    char* password;
    double balance;
    bool admin;

   // Ticket tickets[100];
    PointerVector<Ticket> tickets;
   // int ticketCount;

    PointerVector<Movie> watched;
    PointerVector<RatedMovie> ratedMovies;

   // PointerVector<Movie> ratedMovieIds;
   // int* ratings = nullptr;
   // int ratingsSize = 0;

public:
    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in, const CinemaSystem& system);
    User();
    User(const char* name, const char* pass, double balance, bool isAdmin);
    User(const User& other);
    User& operator=(const User& other);
    ~User();

    const char* getUsername() const;
    bool checkPassword(const char* pass) const;
    const char* getPassword() const;
    double getBalance() const;
    bool isAdmin() const;
    void setAdmin(bool);

    void deposit(double amount);
    bool spend(double amount);

    void addTicket(const Ticket* ticket);
    void listTickets() const;

    void addWatched(Movie* movie);
    void listWatched() const;
    bool hasWatched(int movieId) const;

    void rateMovie(Movie* movie, int rating);
    int getRatingFor(int movieId) const;
    const PointerVector<RatedMovie>& getRatedMovies() const;

    int getTicketCount() const;
    const Ticket& getTicketAt(int index) const;

    User* clone() const;
};

#endif