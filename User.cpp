#include "User.h"
#include "Utils.h"
#include "Ticket.h"
#include "CinemaSystem.h"
#include "RatedMovie.h"
#include <iostream>
#include <cstring>
#include<fstream> 

User::User()
    : username(nullptr), password(nullptr),
    balance(0.0), admin(false), tickets(100, true),
    watched(100, false), ratedMovies(100, false) {}

User::User(const char* name, const char* pass, double bal, bool isAdmin)
    : balance(bal), admin(isAdmin),tickets(100, true),
    watched(100, false), ratedMovies(100, false) {
    if (!name || !pass) throw std::invalid_argument("Username and password cannot be null.");
    username = Utils::copyStr(name);
    password = Utils::copyStr(pass);
}

User::User(const User& other)
    : balance(other.balance), admin(other.admin), tickets(100,true),
    watched(100, false), ratedMovies(100, false) {
    username = Utils::copyStr(other.username);
    password = Utils::copyStr(other.password);
    for (int i = 0; i < other.tickets.getSize(); ++i)
        tickets.push_back(other.tickets[i].clone());

    for (int i = 0; i < other.watched.getSize(); ++i)
        // addWatched(other.watched[i]);
        watched.push_back(&other.watched[i]);

    for (int i = 0; i < other.ratedMovies.getSize(); ++i)
        ratedMovies.push_back(other.ratedMovies[i].clone());
}

User& User::operator=(const User& other) {
    if (this != &other) {
        delete[] username;
        delete[] password;
        tickets.clear();
        watched.clear();
        ratedMovies.clear();

        balance = other.balance;
        admin = other.admin;

        username = Utils::copyStr(other.username);
        password = Utils::copyStr(other.password);

        for (int i = 0; i < other.tickets.getSize(); ++i)
            tickets.push_back(other.tickets[i].clone());

        for (int i = 0; i < other.watched.getSize(); ++i)
            //addWatched(other.watched[i]);
            watched.push_back(&other.watched[i]);

        for (int i = 0; i < other.ratedMovies.getSize(); ++i)
            ratedMovies.push_back(other.ratedMovies[i].clone());
    }
    return *this;
}

User::~User() {
    delete[] username;
    delete[] password;
    tickets.clear();
    watched.clear();
    ratedMovies.clear();
}

const char* User::getUsername() const { return username; }

bool User::checkPassword(const char* pass) const {
    return std::strcmp(password, pass) == 0;
}

const char* User::getPassword() const {
    return password;
}

double User::getBalance() const { return balance; }
bool User::isAdmin() const { return admin; }
void User::setAdmin(bool a) { admin = a; }

void User::deposit(double amount) { 
    if (amount < 0) throw std::invalid_argument("Cannot deposit negative amount.");
    balance += amount; }

bool User::spend(double amount) {
    if (amount < 0) return false;
    if (balance >= amount) {
        balance -= amount;
        return true;
    }
    return false;
}

void User::addTicket(const Ticket* t) {
    if (!t) throw std::invalid_argument("Cannot add null ticket.");
        tickets.push_back(t);
}

void User::listTickets() const {
    for (int i = 0; i < tickets.getSize(); ++i)
        tickets[i].print();
}

void User::addWatched(Movie* movie) {
    if (!movie) throw std::invalid_argument("Cannot add null movie to watched.");
    watched.push_back(movie);
}

void User::listWatched() const {
    for (int i = 0; i < watched.getSize(); ++i)
        watched[i].printInfo();
       // std::cout << "Watched: " << watched[i].getTitle() << "\n";
}

bool User::hasWatched(int movieId) const {
    for (int i = 0; i < watched.getSize(); ++i)
        if (watched[i].getId() == movieId)
            return true;
    return false;
}

void User::rateMovie(Movie* movie, int rating) {
    if (!movie) throw std::invalid_argument("Cannot rate null movie.");
    if (rating < 0 || rating > 10) throw std::invalid_argument("Rating must be in [0, 10]");
    for (int i = 0; i < ratedMovies.getSize(); ++i) {
        if (ratedMovies[i].getMovie()->getId() == movie->getId()) {
            ratedMovies[i].setRating(rating);
            return;
        }
    }
    ratedMovies.push_back(new RatedMovie(movie, rating));
}

int User::getRatingFor(int movieId) const {
    for (int i = 0; i < ratedMovies.getSize(); ++i)
        if (ratedMovies[i].getMovie()->getId() == movieId)
            return ratedMovies[i].getRating();
    throw std::runtime_error("User has not rated this movie.");
}

const PointerVector<RatedMovie>& User::getRatedMovies() const {
    return ratedMovies;
}

int User::getTicketCount() const {
    return tickets.getSize();
}

const Ticket& User::getTicketAt(int index) const {
   // return tickets[index];
    if (index<0 || index >= tickets.getSize()) {
        throw std::out_of_range("Invalid index of ticket");
    }
    return tickets[index]; // tickets å PointerVector<Ticket>
}

void User::serialize(std::ofstream& out) const {
    Utils::writeString(out, username);
    Utils::writeString(out, password);
    out.write((const char*)&balance, sizeof(balance));
    out.write((const char*)&admin, sizeof(admin));

    int ticketCount = tickets.getSize();
    out.write((const char*)&ticketCount, sizeof(ticketCount));
    for (int i = 0; i < ticketCount; ++i)
        tickets[i].serialize(out);

    int watchedSize = watched.getSize();
    out.write((const char*)&watchedSize, sizeof(watchedSize));
    for (int i = 0; i < watchedSize; ++i) {
        int id = watched[i].getId();
        out.write((const char*)&id, sizeof(id));
    }

    int ratedSize = ratedMovies.getSize();
    out.write((const char*)&ratedSize, sizeof(ratedSize));
    for (int i = 0; i < ratedSize; ++i) {
        ratedMovies[i].serialize(out);
    }
        //out.write((const char*)&ratedMovieIds[i].getId(), sizeof(int));

   // out.write((const char*)ratings, sizeof(ratings)); // ratings[100]
}

void User::deserialize(std::ifstream& in, const CinemaSystem& system) {
    delete[] username;
    delete[] password;

    username = Utils::readString(in);
    password = Utils::readString(in);

    in.read((char*)&balance, sizeof(balance));
    in.read((char*)&admin, sizeof(admin));

    int ticketCount = 0;
    in.read((char*)&ticketCount, sizeof(ticketCount));
    tickets.clear();
    for (int i = 0; i < ticketCount; ++i) {
        Ticket* t = new Ticket();
        t->deserialize(in);
        tickets.push_back(t);
    }
      

    int watchedSize = 0;
    in.read((char*)&watchedSize, sizeof(watchedSize));
    watched.clear();
    for (int i = 0; i < watchedSize; ++i) {
       // int temp;
        //in.read((char*)&temp, sizeof(temp));
        //watched.push_back(new int(temp));
        int movieId;
        in.read((char*)&movieId, sizeof(movieId));
       const  Movie* movie = system.getMovieById(movieId);
       if (movie) watched.push_back(const_cast<Movie*>(movie));
       else 
           throw std::runtime_error(std::string("Movie not found during User::deserialize."));
    }

    int ratedSize = 0;
    in.read((char*)&ratedSize, sizeof(ratedSize));
    ratedMovies.clear();
    for (int i = 0; i < ratedSize; ++i) {
        RatedMovie* rm = new RatedMovie();
        rm->deserialize(in, system.getAllMovies());
        ratedMovies.push_back(rm);
    }
}

User* User::clone() const {
    return new User(*this);
}