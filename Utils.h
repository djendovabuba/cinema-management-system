#pragma once
#ifndef UTILS_H
#define UTILS_H

//#include "PointerVector.h"
#include <functional>
#include <iostream>
#include <string>

namespace Utils {
    // "HH:MM" -> 60 * HH + MM
    int timeStrToMinutes(const char* timeStr);

    bool timesOverlap(const char* start1, const char* end1,
        const char* start2, const char* end2);

    bool isValidTime(const char* timeStr);

    bool isDateBefore(const char* date1, const char* date2); // "YYYY-MM-DD"

    bool isDigit(const char symbol);

    char* copyStr(const char* source);

    char* getCurrentDateStr(); // "YYYY-MM-DD"

    void writeString(std::ostream& out, const char* str);
    char* readString(std::istream& in);

    void intToStr(int value, char* buffer);

    bool isValidDate(const char* dateStr); // "YYYY-MM-DD"

    bool isValidRating(double r); // 0.0 to 10.0

    bool isValidDuration(int minutes); // > 0 and reasonable max (e.g. 500)

    bool isPositiveInt(const char* str); // e.g. for IDs

    bool isValidGenre(const char* genre); // "Action", "Drama", "Documentary"
}

#endif