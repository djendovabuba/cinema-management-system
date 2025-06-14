#ifndef POINTER_VECTOR_HPP
#define POINTER_VECTOR_HPP

#include <stdexcept>
#include <type_traits>
#include "PointerVector.h"

template<class T>
PointerVector<T>::PointerVector(bool owns, int initialCapacity)
    : size(0), capacity(initialCapacity), ownsElements(owns) {
    data = new T* [capacity];
}

template<class T>
void PointerVector<T>::free() {
    if (ownsElements) {
        for (int i = 0; i < size; ++i)
            delete data[i];
    }
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

template<class T>
PointerVector<T>::~PointerVector() {
    free();
}

template<class T>
void PointerVector<T>::resize() {
    capacity = (capacity == 0) ? 4 : capacity * 2;
    T** newData = new T * [capacity];
    for (int i = 0; i < size; ++i)
        newData[i] = data[i];
    delete[] data;
    data = newData;
}

/*template<class T>
void PointerVector<T>::push_back(const T& value) {
    if (size >= capacity)
        resize();
    if (ownsElements) {
        //const T* ptr = &value;
        data[size++] =value.clone();
    }
    else {
        data[size++] = const_cast<T*>(&value);
    }
}*/

template<class T>
void PointerVector<T>::push_back(const T* value) {
    if (size >= capacity)
        resize();

    if (ownsElements) {
       // if constexpr (requires{ value->clone(); }) {
           data[size++] = value->clone(); 
           // data[size++] = new T(*value);
           // data[size++] = const_cast<T*>(value->clone());
     //  }
       // else {
       //  data[size++] = new T(*value);  
       //}
    }
    else {
        //data[size++] = const_cast<T*>(value);   
        //data[size++] = value;
        data[size++] = const_cast<T*>(value);
    }
}

template<class T>
void PointerVector<T>::push_back(T* value) {
    if (!value)
        throw std::invalid_argument("Null pointer passed to push_back.");

    if (size >= capacity)
        resize();

    if (ownsElements) {
        data[size++] = value->clone();  // copy with clone(), polymorf
    }
    else {
        data[size++] = value;  //without cast, safe
    }
}

template<class T>
T* PointerVector<T>::getPointer(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");
    return data[index];
}

template<class T>
const T* PointerVector<T>::getPointer(int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");
    return data[index];
}

template<class T>
T& PointerVector<T>::operator[](int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index in PointerVector");
    return *data[index];
}

template<class T>
const T& PointerVector<T>::operator[](int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index in PointerVector");
    return *data[index];
}

template<class T>
int PointerVector<T>::getSize() const {
    return size;
}

template<class T>
void PointerVector<T>::clear() {
    if (ownsElements) {
        for (int i = 0; i < size; ++i)
            delete data[i];
    }
    size = 0;
}

template<class T>
void PointerVector<T>::removeAt(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index in PointerVector");
    if (ownsElements)
        delete data[index];
    for (int i = index; i < size - 1; ++i)
        data[i] = data[i + 1];
    --size;
}

#endif