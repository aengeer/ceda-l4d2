#pragma once
#include <cstdint>

template <typename T>
class CUtlVector {
public:
    // non const indexing
    constexpr T& operator[](size_t index) {
        return memory[index];
    }

    // const indexing
    constexpr const T& operator[](size_t index) const {
        return memory[index];
    }

    T* memory;
    int allocCount;
    int growSize;
    int size;
    T* elements;
};
