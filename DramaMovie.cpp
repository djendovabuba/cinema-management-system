#include "DramaMovie.h"
#include "Utils.h"
#include <cstring>
#include <fstream>

DramaMovie::DramaMovie()
    : Movie(), hasComedyElements(false) {
}

DramaMovie::DramaMovie(int id, const char* title, double rating, int duration,
    int year, int hallId, const char* date,
    const char* startTime, const char* endTime,
    bool hasComedy)
    : Movie(id, title, rating, duration, year, hallId, date, startTime, endTime),
    hasComedyElements(hasComedy) {
}

DramaMovie::DramaMovie(const DramaMovie& other)
    : Movie(other), hasComedyElements(other.hasComedyElements) {
}

DramaMovie& DramaMovie::operator=(const DramaMovie& other) {
    if (this != &other) {
        Movie::operator=(other);
        hasComedyElements = other.hasComedyElements;
    }
    return *this;
}

DramaMovie::~DramaMovie() {}

double DramaMovie::getPrice() const {
    return 7.0 + (hasComedyElements ? 2.0 : 0.0);
}

void DramaMovie::printInfo() const {
    std::cout << "[Drama] " << getTitle() << " (" << year << ") "
        << "Rating: " << rating
        << " | Comedy: " << (hasComedyElements ? "Yes" : "No")
        << " | Price: " << getPrice() << "\n";
}

void DramaMovie::serialize(std::ofstream& out) const {
    if (!out)
        throw std::ios_base::failure("Output stream not open.");
    Utils::writeString(out, "Drama");
    serializeCommon(out);
}

void DramaMovie::deserialize(std::ifstream& in) {
    if (!in)
        throw std::ios_base::failure("Input stream not open.");
    deserializeCommon(in);
  //  in.read((char*)&hasComedyElements, sizeof(hasComedyElements));
}