#include<fstream>
#include "Movie.h"
#include "Utils.h"
#include "MovieFactory.h"
#include <cstring>


void Movie::free() {
    delete[] title;
    delete[] date;
    delete[] startTime;
    delete[] endTime;
}

void Movie::copyFrom(const Movie& other) {
    id = other.id;
    rating = other.rating;
    duration = other.duration;
    year = other.year;
    hallId = other.hallId;

    title = Utils::copyStr(other.title);
    date = Utils::copyStr(other.date);
    startTime = Utils::copyStr(other.startTime);
    endTime = Utils::copyStr(other.endTime);
}

Movie::Movie()
    : id(-1), title(nullptr), rating(0.0), duration(0), year(0),
    hallId(-1), date(nullptr), startTime(nullptr), endTime(nullptr) {
}

Movie::Movie(int id, const char* title, double rating, int duration, int year,
    int hallId, const char* date, const char* start, const char* end)
    : id(id), rating(rating), duration(duration), year(year), hallId(hallId) {

    if (!title || !date || !start || !end)
        throw std::invalid_argument("Null argument passed to Movie constructor.");

    if (rating < 0.0 || rating > 10.0)
        throw std::invalid_argument("Rating must be between 0 and 10.");

    if (duration <= 0)
        throw std::invalid_argument("Duration must be positive.");

    if (year <= 1800 || year >= 2100)
        throw std::invalid_argument("Year is not in a valid range.");

    this->title = Utils::copyStr(title);
    this->date = Utils::copyStr(date);
    this->startTime = Utils::copyStr(start);
    this->endTime = Utils::copyStr(end);
}

Movie::Movie(const Movie& other) {
    copyFrom(other);
}

Movie& Movie::operator=(const Movie& other) {
    if (this != &other) {
        free();
        copyFrom(other);
    }
    return *this;
}

Movie::~Movie() {
    free();
}

int Movie::getId() const { return id; }
void Movie::setId(int i) { id = i; }

const char* Movie::getTitle() const { return title; }
void Movie::setTitle(const char* t) {
    if (!t)
        throw std::invalid_argument("Title cannot be null.");
    delete[] title;
    title = Utils::copyStr(t);
}

int Movie::getHallId() const { return hallId; }
void Movie::setHallId(int hallId) { this->hallId = hallId; }

const char* Movie::getDate() const { return date; }
const char* Movie::getStartTime() const { return startTime; }
const char* Movie::getEndTime() const { return endTime; }

void Movie::serializeCommon(std::ofstream& out) const {
    if (!out)
        throw std::ios_base::failure("Output stream is not open.");
    out.write((char*)&id, sizeof(id));
    out.write((char*)&rating, sizeof(rating));
    out.write((char*)&duration, sizeof(duration));
    out.write((char*)&year, sizeof(year));
    out.write((char*)&hallId, sizeof(hallId));
    Utils::writeString(out, title);
    Utils::writeString(out, date);
    Utils::writeString(out, startTime);
    Utils::writeString(out, endTime);
}

void Movie::deserializeCommon(std::ifstream& in) {
    if (!in)
        throw std::ios_base::failure("Input stream is not open.");

    in.read((char*)&id, sizeof(id));
    in.read((char*)&rating, sizeof(rating));
    in.read((char*)&duration, sizeof(duration));
    in.read((char*)&year, sizeof(year));
    in.read((char*)&hallId, sizeof(hallId));
    title = Utils::readString(in);
    date = Utils::readString(in);
    startTime = Utils::readString(in);
    endTime = Utils::readString(in);

    if (!title || !date || !startTime || !endTime)
        throw std::runtime_error("Deserialized Movie has null string field.");
}