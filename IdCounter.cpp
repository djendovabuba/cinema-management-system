#include "IdCounter.h"
#include "Utils.h"
#include <cstring>

void IdCounter::free() {
    delete[] name;
    name = nullptr;
}

void IdCounter::copy(const IdCounter& other) {
    name = Utils::copyStr(other.name);
    value = other.value;
}

IdCounter::IdCounter() : name(nullptr), value(0) {}

IdCounter::IdCounter(const char* name, int start)
    : name(Utils::copyStr(name)), value(start) {
}

IdCounter::IdCounter(const IdCounter& other) {
    copy(other);
}

IdCounter& IdCounter::operator=(const IdCounter& other) {
    if (this != &other) {
        free();
        copy(other);
    }
    return *this;
}

IdCounter::~IdCounter() {
    free();
}

IdCounter* IdCounter::clone() const {
    return new IdCounter(*this);
}

const char* IdCounter::getName() const {
    return name;
}

int IdCounter::getValue() const {
    return value;
}

void IdCounter::increment() {
    ++value;
}

void IdCounter::serialize(std::ofstream& out) const {
    Utils::writeString(out, name);
    out.write((const char*)&value, sizeof(value));
}

void IdCounter::deserialize(std::ifstream& in) {
    name = Utils::readString(in);
    in.read((char*)&value, sizeof(value));
}