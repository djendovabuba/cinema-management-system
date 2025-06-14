#ifndef POINTER_VECTOR_H
#define POINTER_VECTOR_H

#pragma once
#include <cstddef>
#include <stdexcept>

template<class T>
class PointerVector {
private:
    T** data;
    int size;
    int capacity;
    bool ownsElements;

    void resize();
    void free();

public:
    PointerVector(bool owns = true, int initialCapacity = 4);
    ~PointerVector();
    PointerVector(const PointerVector&) = delete;
    PointerVector& operator=(const PointerVector&) = delete;


    //void push_back(const T& value);      // copy clone() if ownsElements
    void push_back(const T* ptr); 
    void push_back(T* value);// adding pointer
    void removeAt(int index);
    T& operator[](int index);
    const T& operator[](int index) const;
    int getSize() const;
    void clear();
    T* getPointer(int index);
    const T* getPointer(int index) const;
};

#include "PointerVector.hpp"
#endif
