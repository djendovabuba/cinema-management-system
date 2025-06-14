#include "DocumentaryMovie.h"
#include "Utils.h"
#include <cstring>
#include <fstream>

DocumentaryMovie::DocumentaryMovie()
    : Movie(), theme(nullptr), isBasedOnTrueEvents(false) {
}

DocumentaryMovie::DocumentaryMovie(int id, const char* title, double rating, int duration,
    int year, int hallId, const char* date,
    const char* startTime, const char* endTime,
    const char* theme, bool basedOnTrue)
    : Movie(id, title, rating, duration, year, hallId, date, startTime, endTime),
    isBasedOnTrueEvents(basedOnTrue) {
    if (!theme)
        throw std::invalid_argument("Theme cannot be null.");
    this->theme = Utils::copyStr(theme);
}

DocumentaryMovie::DocumentaryMovie(const DocumentaryMovie& other)
    : Movie(other), isBasedOnTrueEvents(other.isBasedOnTrueEvents) {
    theme = Utils::copyStr(other.theme);
}

DocumentaryMovie& DocumentaryMovie::operator=(const DocumentaryMovie& other) {
    if (this != &other) {
        Movie::operator=(other);
        delete[] theme;
        theme = Utils::copyStr(other.theme);
        isBasedOnTrueEvents = other.isBasedOnTrueEvents;
    }
    return *this;
}

DocumentaryMovie::~DocumentaryMovie() {
    delete[] theme;
}

double DocumentaryMovie::getPrice() const {
    return 5.0 + (isBasedOnTrueEvents ? 3.0 : 0.0);
}

void DocumentaryMovie::printInfo() const {
    std::cout << "[Documentary] " << title << " (" << year << ") Theme: " << theme
        << " | Based on true events: " << (isBasedOnTrueEvents ? "Yes" : "No")
        << " | Price: " << getPrice() << "\n";
}

void DocumentaryMovie::serialize(std::ofstream& out) const {
    if (!out)
        throw std::ios_base::failure("Output stream not open.");
    Utils::writeString(out, "Documentary");
    serializeCommon(out);
}

void DocumentaryMovie::deserialize(std::ifstream& in) {
    if (!in)
        throw std::ios_base::failure("Input stream not open.");
    deserializeCommon(in);
    theme = Utils::readString(in);
    if (!theme)
        throw std::runtime_error("Theme string is null after deserialization.");
}