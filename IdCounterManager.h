#pragma once
#include "IdCounter.h"
#include "PointerVector.hpp"

class IdCounterManager {

    PointerVector<IdCounter> counters;

public:
    IdCounterManager();
    ~IdCounterManager();

    IdCounterManager(const IdCounterManager& other);
    IdCounterManager& operator=(const IdCounterManager& other);

    int generateNextId(const char* name);
    int peekCurrentId(const char* name) const;

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);

private:
    IdCounter* find(const char* name) const;
};