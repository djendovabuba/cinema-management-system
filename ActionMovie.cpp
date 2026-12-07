#include "ActionMovie.h"
#include "Utils.h"
#include <cstring>
#include <fstream>

ActionMovie::ActionMovie()
    : Movie(), actionIntensity(0) {
}

ActionMovie::ActionMovie(int id, const char* title, double rating, int duration,
    int year, int hallId, const char* date,
    const char* startTime, const char* endTime,
    int intensity)
    : Movie(id, title, rating, duration, year, hallId, date, startTime, endTime) {
    if (intensity < 0)
        throw std::invalid_argument("Action intensity must be non-negative.");

    actionIntensity = intensity;
}

ActionMovie::ActionMovie(const ActionMovie& other)
    : Movie(other), actionIntensity(other.actionIntensity) {
}

ActionMovie& ActionMovie::operator=(const ActionMovie& other) {
    if (this != &other) {
        Movie::operator=(other);
        actionIntensity = other.actionIntensity;
    }
    return *this;
}

ActionMovie::~ActionMovie() {}

double ActionMovie::getPrice() const {
    return 9.0 + (actionIntensity * 1.5);
}

void ActionMovie::printInfo() const {
    std::cout << "[Action] " << title << " (" << year << ") "
        << "Rating: " << rating << " | Intensity: " << actionIntensity
        << " | Price: " << getPrice() << "\n";
}

void ActionMovie::serialize(std::ofstream& out) const {
    if (!out)
        throw std::ios_base::failure("Output stream is not open.");
    Utils::writeString(out, "Action");
    serializeCommon(out);
    out.write((char*)&actionIntensity, sizeof(actionIntensity));
}

void ActionMovie::deserialize(std::ifstream& in) {
    if (!in)
        throw std::ios_base::failure("Input stream is not open.");
    deserializeCommon(in);
    in.read((char*)&actionIntensity, sizeof(actionIntensity));
    if (actionIntensity < 0)
        throw std::runtime_error("Invalid action intensity during deserialization.");
}
