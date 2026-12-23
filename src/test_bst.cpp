// test_bst.cpp - checks BSTStore against ArrayStore.
#include <iostream>
#include "BST.h"
#include "DynamicArray.h"
using namespace std;

void check(const string &label, bool ok) {
    cout << label << (ok ? "PASS" : "FAIL") << endl;
}

int main() {
    DynamicArray<Item> items;
    if (!loadItems("data/items_10000.csv", items)) {
        cout << "ERROR: data/items_10000.csv not found" << endl;
        return 1;
    }

    ArrayStore arrayStore;
    BSTStore bstStore;
    for (int i = 0; i < items.size(); i++) {
        arrayStore.insert(items[i]);
        bstStore.insert(items[i]);
    }
    cout << "Loaded: " << bstStore.size() << endl;

    bool allFound = true;
    bool sameCategory = true;
    bool sameLocation = true;
    for (int i = 0; i < items.size(); i++) {
        const Item *found = bstStore.find(items[i].category, items[i].id);
        if (!found || found->name != items[i].name) allFound = false;
    }
    for (int i = 0; i < 200; i++) {
        DynamicArray<const Item *> a, b;
        arrayStore.searchByCategory(items[i].category, a);
        bstStore.searchByCategory(items[i].category, b);
        if (a.size() != b.size()) sameCategory = false;
        a.clear();
        b.clear();
        arrayStore.searchByLocation(items[i].location, a);
        bstStore.searchByLocation(items[i].location, b);
        if (a.size() != b.size()) sameLocation = false;
    }
    check("Find all items:  ", allFound);
    check("Find missing:    ", bstStore.find("Books", -1) == nullptr);
    check("Category search: ", sameCategory);
    check("Location search: ", sameLocation);
    cout << "Height, random order: " << bstStore.height() << endl;

    // Sorted input: ids 1, 2, 3, ... under one key make a chain.
    BST sortedTree;
    DynamicArray<Item *> sortedItems;
    for (int i = 1; i <= 10000; i++) {
        Item *item = new Item();
        item->id = i;
        sortedItems.add(item);
        sortedTree.insert("Books", item);
    }
    cout << "Height, sorted order: " << sortedTree.height() << endl;
    for (int i = 0; i < sortedItems.size(); i++) delete sortedItems[i];
    return 0;
}
