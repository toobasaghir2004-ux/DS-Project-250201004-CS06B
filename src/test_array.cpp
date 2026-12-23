// test_array.cpp - quick correctness check for ArrayStore.
#include <iostream>
#include "DynamicArray.h"
using namespace std;

int main() {
    DynamicArray<Item> items;
    if (!loadItems("data/items_10000.csv", items)) {
        cout << "ERROR: data/items_10000.csv not found" << endl;
        return 1;
    }

    ArrayStore store;
    for (int i = 0; i < items.size(); i++) store.insert(items[i]);
    cout << "Loaded: " << store.size() << endl;

    // Last record = worst case for a linear scan.
    const Item &last = items[items.size() - 1];
    const Item *found = store.find(last.category, last.id);
    cout << "Find existing: " << (found ? "PASS" : "FAIL") << endl;
    cout << "Find missing:  "
         << (store.find("Books", -1) == nullptr ? "PASS" : "FAIL") << endl;

    DynamicArray<const Item *> results;
    store.searchByCategory("Books", results);
    cout << "Books: " << results.size() << endl;

    results.clear();
    store.searchByLocation("Library", results);
    cout << "Library: " << results.size() << endl;
    return 0;
}
