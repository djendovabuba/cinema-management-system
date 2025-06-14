#pragma once
#include <fstream>

class IdCounter {
    char* name;
    int value;

    void copy(const IdCounter& other);
    void free();

public:
    IdCounter();
    IdCounter(const char* name, int start = 1);
    IdCounter(const IdCounter& other);
    IdCounter& operator=(const IdCounter& other);
    ~IdCounter();

    IdCounter* clone() const;

    const char* getName() const;
    int getValue() const;
    void increment();

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);
};