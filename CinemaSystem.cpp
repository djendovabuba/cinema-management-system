#include "CinemaSystem.h"
#include "Utils.h"
#include "ActionMovie.h"
#include "DramaMovie.h"
#include "DocumentaryMovie.h"
#include "CommandFactory.h"
#include "IdCounterManager.h"
#include "PointerVector.hpp"
#include "HandleCommand.h"
#include <sstream>
#include <iostream>
#include <cstring>
#include <fstream>

void CinemaSystem::free() {
    movies.clear();
    users.clear();
    halls.clear();
    tickets.clear();
    currentUser = nullptr;
    hasUserLoggedIn = false;
}

void CinemaSystem::copyFrom(const CinemaSystem& other) {
    for (int i = 0; i < other.movies.getSize(); ++i)
        movies.push_back(other.movies.getPointer(i)->clone());
    for (int i = 0; i < other.users.getSize(); ++i)
        // users.push_back(new User(other.users[i]));
        users.push_back(other.users.getPointer(i)->clone());
    for (int i = 0; i < other.halls.getSize(); ++i)
        halls.push_back(new Hall(other.halls[i]));
    for (int i = 0; i < other.tickets.getSize(); ++i)
        tickets.push_back(new Ticket(other.tickets[i]));

    currentUser = nullptr;
    hasUserLoggedIn = other.hasUserLoggedIn;
}

CinemaSystem::CinemaSystem()
    : currentUser(nullptr), hasUserLoggedIn(false)
{
    std::ifstream in("cinema.bin", std::ios::binary);
    if (in.is_open()) {
        loadFromFile(in);
        in.close();
    }
}

CinemaSystem::CinemaSystem(const CinemaSystem& other) {
    copyFrom(other);
}

CinemaSystem& CinemaSystem::operator=(const CinemaSystem& other) {
    if (this != &other) {
        free();
        copyFrom(other);
    }
    return *this;
}

CinemaSystem::~CinemaSystem() {
    std::ofstream out("cinema.bin", std::ios::binary);
    if (out.is_open()) {
        saveToFile(out);
        out.close();
    }
    logout();
    free();
}

// ----------- add --------------

void CinemaSystem::addUser(User* user) {
    if (!user) throw std::invalid_argument("Null user cannot be added.");
    users.push_back(user);
}

void CinemaSystem::addMovie(Movie* movie) {
    if (!movie) throw std::invalid_argument("Null movie cannot be added.");
    movies.push_back(movie);
}

void CinemaSystem::addHall(Hall* hall) {
    if (!hall) throw std::invalid_argument("Null hall cannot be added.");
    halls.push_back(hall);
}

void CinemaSystem::addTicket(Ticket* ticket) {
    if (!ticket) throw std::invalid_argument("Null ticket cannot be added.");
    tickets.push_back(ticket);
}/////new

// ----------- get -------------

Movie* CinemaSystem::getMovieById(int id) {
    for (int i = 0; i < movies.getSize(); ++i)
        if (movies[i].getId() == id)
            return &movies[i];
    throw std::out_of_range("Movie with the given ID not found.");
}

const Movie* CinemaSystem::getMovieById(int id) const {
    for (int i = 0; i < movies.getSize(); ++i)
        if (movies[i].getId() == id)
            return &movies[i];
    throw std::out_of_range("Movie with the given ID not found.");
}

User* CinemaSystem::getUserByName(const char* name) {
    if (!name) throw std::invalid_argument("Username cannot be null.");
    for (int i = 0; i < users.getSize(); ++i) {
        if (strcmp(users[i].getUsername(), name) == 0)
            return &users[i];
    }
   // return nullptr;
    throw std::out_of_range("User with given name not found.");
}

const User* CinemaSystem::getUserByName(const char* name) const {
    if (!name) throw std::invalid_argument("Username cannot be null.");
    for (int i = 0; i < users.getSize(); ++i)
        if (strcmp(users[i].getUsername(), name) == 0)
            return &users[i];
    throw std::out_of_range("User with given name not found.");
}

Hall* CinemaSystem::getHallById(int id) {
    for (int i = 0; i < halls.getSize(); ++i)
        if (halls[i].getId() == id)
            return &halls[i];
    throw std::out_of_range("Hall with the given ID not found.");
}

const Hall* CinemaSystem::getHallById(int id) const {
    for (int i = 0; i < halls.getSize(); ++i)
        if (halls[i].getId() == id)
            return &halls[i];
    throw std::out_of_range("Hall with the given ID not found.");
}

Movie* CinemaSystem::getMovieAt(int index) {
    if (index >= 0 && index < movies.getSize())
        return &movies[index];
    return nullptr;
}

const Movie* CinemaSystem::getMovieAt(int index) const {
    if (index >= 0 && index < movies.getSize())
        return &movies[index];
    return nullptr;
}

User* CinemaSystem::getUserAt(int index) {
    if (index >= 0 && index < users.getSize())
        return &users[index];
    return nullptr;
}

const User* CinemaSystem::getUserAt(int index) const {
    if (index >= 0 && index < users.getSize())
        return &users[index];
    return nullptr;
}

// ----------- Remove --------------

void CinemaSystem::removeMovieById(int id) {
    for (int i = 0; i < movies.getSize(); ++i) {
        if (movies[i].getId() == id) {
            movies.removeAt(i);
            return;;
        }
    }
    throw std::out_of_range("Movie with the given ID not found.");
}

void CinemaSystem::removeUserByName(const char* name) {
    for (int i = 0; i < users.getSize(); ++i) {
        if (strcmp(users[i].getUsername(), name) == 0) {
            users.removeAt(i);
            return;
        }
    }
    throw std::out_of_range("User with the given name not found.");
}

void CinemaSystem::removeHaul(int id) {
    for (int i = 0; i < halls.getSize(); ++i) {
        if (halls[i].getId() == id) {
            halls.removeAt(i); 
            return;
        }
    }
}

// ----------- ID generation with IdCounterManager -------------

int CinemaSystem::generateMovieId() const {
    return const_cast<IdCounterManager&>(idManager).generateNextId("movie");
}

int CinemaSystem::generateHallId() const {
    return const_cast<IdCounterManager&>(idManager).generateNextId("hall");
}

IdCounterManager& CinemaSystem::getIdManager() {
    return idManager;
}
/*int CinemaSystem::generateMovieId() const {
    int maxId = 0;
    for (int i = 0; i < movies.getSize(); ++i)
        if (movies[i].getId() > maxId)
            maxId = movies[i].getId();
    return maxId + 1;
}

int CinemaSystem::generateHallId() const {
    int maxId = 0;
    for (int i = 0; i < halls.getSize(); ++i)
        if (halls[i].getId() > maxId)
            maxId = halls[i].getId();
    return maxId + 1;
}*/

const PointerVector<Movie>& CinemaSystem::getAllMovies() const {
    return movies;
}

int CinemaSystem::getMovieCount() const {
    return movies.getSize();
}

int CinemaSystem::getUserCount() const {
    return users.getSize();
}

void CinemaSystem::setCurrentUser(User* user) {
   // for (int i = 0; i < users.getSize(); ++i)
       // if (strcmp(users[i].getUsername(), user.getUsername()) == 0) {
            hasUserLoggedIn = true;
         //   currentUser = &users[i];
            currentUser = user;
           // return;
      //  }
}

User* CinemaSystem::getCurrentUser() {
    return hasUserLoggedIn ? currentUser : nullptr;
}

const User* CinemaSystem::getCurrentUser() const {
    return hasUserLoggedIn ? currentUser : nullptr;
}

void CinemaSystem::logout() {
    currentUser = nullptr;
    hasUserLoggedIn = false;
}

// ----------- serialize ------------

void CinemaSystem::saveToFile(std::ofstream& out) const {
    int movieCount = movies.getSize();
    out.write((char*)&movieCount, sizeof(movieCount));
    for (int i = 0; i < movieCount; ++i) {
        movies[i].serialize(out);
    }

    int userCount = users.getSize();
    out.write((char*)&userCount, sizeof(userCount));
    for (int i = 0; i < userCount; ++i) {
        users[i].serialize(out);
    }

    int hallCount = halls.getSize();
    out.write((char*)&hallCount, sizeof(hallCount));
    for (int i = 0; i < hallCount; ++i) {
        halls[i].serialize(out);
    }

    int ticketCount = tickets.getSize();
    out.write((char*)&ticketCount, sizeof(ticketCount));
    for (int i = 0; i < ticketCount; ++i) {
        tickets[i].serialize(out);
    }
    idManager.serialize(out);
}

void CinemaSystem::loadFromFile(std::ifstream& in) {
    if (!in)
        throw std::ios_base::failure("Input stream is not open.");

    int movieCount;
    in.read((char*)&movieCount, sizeof(movieCount));
    for (int i = 0; i < movieCount; ++i) {
        char* genre = Utils::readString(in);
        Movie* m = nullptr;
        if (strcmp(genre, "Action") == 0) m = new ActionMovie();
        else if (strcmp(genre, "Drama") == 0) m = new DramaMovie();
        else if (strcmp(genre, "Documentary") == 0) m = new DocumentaryMovie();
        else {
            delete[] genre;
            throw std::runtime_error("Unknown movie genre during deserialization.");
        }
        delete[] genre;

        if (m) {
            m->deserialize(in);
            movies.push_back(m);
            delete m;
        }
    }

    int userCount;
    in.read((char*)&userCount, sizeof(userCount));
    for (int i = 0; i < userCount; ++i) {
        User* u = new User();
        u->deserialize(in, *this);
        users.push_back(u);
    }

    int hallCount;
    in.read((char*)&hallCount, sizeof(hallCount));
    for (int i = 0; i < hallCount; ++i) {
        Hall* h = new Hall();
        h->deserialize(in);
        halls.push_back(h);
    }

    int ticketCount;
    in.read((char*)&ticketCount, sizeof(ticketCount));
    for (int i = 0; i < ticketCount; ++i) {
        Ticket* t = new Ticket();
        t->deserialize(in);
        tickets.push_back(t);
    }
    idManager.deserialize(in);
}


void CinemaSystem::run() {
   
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::string commandName;
        std::istringstream temp(line);
        temp >> commandName;

        std::stringstream commandStream;
        commandStream << line << '\n'; 

        if (commandName == "add-movie") {
            for (int i = 0; i < 4; ++i) {
                std::string extra;
                if (std::getline(std::cin, extra))
                    commandStream << extra << '\n';
            }
        }

        try {
            handleCommand(commandStream, *this);
        }
        catch (const std::exception& e) {
            std::cerr << "Грешка: " << e.what() << "\n";
        }
    }
}