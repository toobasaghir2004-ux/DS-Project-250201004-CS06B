// test_avl.cpp - checks AVLStore against ArrayStore, and each rotation.
#include <iostream>
#include "AVL.h"
#include "DynamicArray.h"
using namespace std;

void check(const string &label, bool ok) {
    cout << label << (ok ? "PASS" : "FAIL") << endl;
}

// Inserts three ids; every rotation case must end with height 2.
bool rotationWorks(int a, int b, int c) {
    Item items[3];
    items[0].id = a;
    items[1].id = b;
    items[2].id = c;
    AVL tree;
    for (int i = 0; i < 3; i++) tree.insert("Books", &items[i]);
    return tree.height() == 2 && tree.isBalanced();
}

int main() {
    DynamicArray<Item> items;
    if (!loadItems("data/items_10000.csv", items)) {
        cout << "ERROR: data/items_10000.csv not found" << endl;
        return 1;
    }

    check("LL rotation:     ", rotationWorks(3, 2, 1));
    check("RR rotation:     ", rotationWorks(1, 2, 3));
    check("LR rotation:     ", rotationWorks(3, 1, 2));
    check("RL rotation:     ", rotationWorks(1, 3, 2));

    ArrayStore arrayStore;
    AVLStore avlStore;
    for (int i = 0; i < items.size(); i++) {
        arrayStore.insert(items[i]);
        avlStore.insert(items[i]);
    }
    cout << "Loaded: " << avlStore.size() << endl;

    bool allFound = true;
    bool sameCategory = true;
    bool sameLocation = true;
    for (int i = 0; i < items.size(); i++) {
        const Item *found = avlStore.find(items[i].category, items[i].id);
        if (!found || found->name != items[i].name) allFound = false;
    }
    for (int i = 0; i < 200; i++) {
        DynamicArray<const Item *> a, b;
        arrayStore.searchByCategory(items[i].category, a);
        avlStore.searchByCategory(items[i].category, b);
        if (a.size() != b.size()) sameCategory = false;
        a.clear();
        b.clear();
        arrayStore.searchByLocation(items[i].location, a);
        avlStore.searchByLocation(items[i].location, b);
        if (a.size() != b.size()) sameLocation = false;
    }
    check("Find all items:  ", allFound);
    check("Find missing:    ", avlStore.find("Books", -1) == nullptr);
    check("Category search: ", sameCategory);
    check("Location search: ", sameLocation);
    check("Balanced:        ", avlStore.isBalanced());
    cout << "Height, random order: " << avlStore.height() << endl;

    // Sorted input made the plain BST 10000 levels deep.
    AVL sortedTree;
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
