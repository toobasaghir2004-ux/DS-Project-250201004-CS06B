// DynamicArray.h - Data Structure 1 (baseline): dynamic array, linear scan.
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <fstream>
#include <string>
#include <utility>
#include "Item.h"

// Growable array written from scratch (no std::vector).
template <typename T>
class DynamicArray {
private:
    T *data;
    int count;     // slots in use
    int capacity;  // slots allocated

    // Moves all elements into a block twice as big. O(n)
    void grow() {
        int newCapacity = capacity * 2;
        T *newData = new T[newCapacity];
        for (int i = 0; i < count; i++) newData[i] = std::move(data[i]);
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicArray() : data(new T[8]), count(0), capacity(8) {}
    ~DynamicArray() { delete[] data; }

    // Copying is disabled so two arrays never delete the same memory.
    DynamicArray(const DynamicArray &) = delete;
    DynamicArray &operator=(const DynamicArray &) = delete;

    // O(1) amortized: only O(n) when the array is full.
    void add(const T &value) {
        if (count == capacity) {
            T copy = value;  // value may live inside the old block
            grow();
            data[count++] = std::move(copy);
            return;
        }
        data[count++] = value;
    }

    T &operator[](int i) { return data[i]; }
    const T &operator[](int i) const { return data[i]; }
    int size() const { return count; }
    int getCapacity() const { return capacity; }
    void clear() { count = 0; }
};

// Reads a CSV file into the array. Returns false if it cannot be opened.
inline bool loadItems(const std::string &path, DynamicArray<Item> &items) {
    std::ifstream file(path);
    if (!file) return false;

    std::string line;
    std::getline(file, line);  // skip header
    while (std::getline(file, line)) {
        Item item;
        if (parseItem(line, item)) items.add(item);
    }
    return true;
}

// Lost and found store that answers every search with a linear scan.
class ArrayStore {
private:
    DynamicArray<Item> items;

public:
    // O(1) amortized
    void insert(const Item &item) { items.add(item); }

    // Finds one exact item. O(n). Returns nullptr if it does not exist.
    const Item *find(const std::string &category, int id) const {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].id == id && items[i].category == category)
                return &items[i];
        }
        return nullptr;
    }

    // Collects every item of a category. O(n)
    void searchByCategory(const std::string &category,
                          DynamicArray<const Item *> &results) const {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].category == category) results.add(&items[i]);
        }
    }

    // Collects every item of a location. O(n)
    void searchByLocation(const std::string &location,
                          DynamicArray<const Item *> &results) const {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].location == location) results.add(&items[i]);
        }
    }

    int size() const { return items.size(); }
};

#endif
