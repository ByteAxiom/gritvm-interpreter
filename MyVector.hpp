#ifndef MYVECTOR_H
#define MYVECTOR_H

#include <vector>

// Custom vector class
class MyVector {
private:
    std::vector<long> data;

public:
    // Add a new value to the end of the vector
    void push_back(long value) {
        data.push_back(value);
    }

    // Completely clear all data from the vector
    void clear() {
        data.clear();
    }

    // Return the current size of the data vector
    size_t size() const {
        return data.size();
    }

    // Get the value stored at a specific memory index
    long get(size_t index) const {
        return data[index];
    }

    // Set the value at a specific memory index
    void set(size_t index, long value) {
        data[index] = value;
    }

    // Insert a new value at a specific index
    void insert(size_t index, long value) {
        data.insert(data.begin() + index, value);
    }

    // Remove the element at a specific index
    void erase(size_t index) {
        data.erase(data.begin() + index);
    }

    // Return a copy of the vector as a standard std::vector
    std::vector<long> toStdVector() const {
        return data;
    }
};

#endif
