#include "IdCounterManager.h"
#include "Utils.h"
#include <cstring>

IdCounterManager::IdCounterManager() {}

IdCounterManager::~IdCounterManager() {}

IdCounterManager::IdCounterManager(const IdCounterManager& other) {
    counters.clear();
    for (int i = 0; i < other.counters.getSize(); ++i)
        counters.push_back(other.counters.getPointer(i)->clone());
   // counters = other.counters;
}

IdCounterManager& IdCounterManager::operator=(const IdCounterManager& other) {
    if (this != &other) {
        counters.clear();
        for (int i = 0; i < other.counters.getSize(); ++i)
            counters.push_back(other.counters.getPointer(i)->clone());
    }
    return *this;
}

IdCounter* IdCounterManager::find(const char* name) const {
    for (int i = 0; i < counters.getSize(); ++i)
        if (std::strcmp(counters[i].getName(), name) == 0)
            return const_cast<IdCounter*>(&counters[i]);
    return nullptr;
}

int IdCounterManager::generateNextId(const char* name) {
    IdCounter* found = find(name);
    if (!found) {
        IdCounter* newCounter = new IdCounter(name, 1);
        counters.push_back(newCounter);
        return 1;
    }
    found->increment();
    return found->getValue();
}

int IdCounterManager::peekCurrentId(const char* name) const {
    IdCounter* found = find(name);
    return found ? found->getValue() : 0;
}

void IdCounterManager::serialize(std::ofstream& out) const {
    int count = counters.getSize();
    out.write((const char*)&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        counters[i].serialize(out);
}

void IdCounterManager::deserialize(std::ifstream& in) {
    int count;
    in.read((char*)&count, sizeof(count));
    for (int i = 0; i < count; ++i) {
        IdCounter* counter = new IdCounter();
        counter->deserialize(in);
        counters.push_back(counter);
    }
}