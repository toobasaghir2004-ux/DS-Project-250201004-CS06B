// main.cpp - menu for the Smart Lost and Found Item Retrieval System.
//
//   main.exe               interactive menu
//   main.exe --benchmark   full benchmark, saved to benchmarks/results.csv
#include <iostream>
#include <string>
#include "AVL.h"
#include "BST.h"
#include "Benchmark.h"
#include "DynamicArray.h"
using namespace std;

const int MAX_SHOWN = 10;

// The same records held in all three structures, for side-by-side timing.
struct System {
    ArrayStore array;
    BSTStore bst;
    AVLStore avl;
    int nextId = 1;

    void insert(const Item &item) {
        array.insert(item);
        bst.insert(item);
        avl.insert(item);
        if (item.id >= nextId) nextId = item.id + 1;
    }
};

string readLine(const string &prompt) {
    cout << prompt;
    string text;
    getline(cin, text);
    if (!text.empty() && text.back() == '\r') text.pop_back();
    return text;
}

// Returns -1 if the text is not a whole number.
int readNumber(const string &prompt) {
    string text = readLine(prompt);
    try {
        size_t used = 0;
        int value = stoi(text, &used);
        return used == text.size() ? value : -1;
    } catch (...) {
        return -1;
    }
}

void printItem(const Item &item) {
    cout << "  #" << item.id << " | " << item.name << " | " << item.category
         << " | " << item.location << " | " << item.date << " | "
         << item.status << endl;
}

void printTimes(double arrayMs, double bstMs, double avlMs) {
    cout << fixed << setprecision(4)
         << "  Dynamic Array: " << arrayMs << " ms" << endl
         << "  BST:           " << bstMs << " ms" << endl
         << "  AVL Tree:      " << avlMs << " ms" << endl;
}

void loadDataset(System *&lostFound) {
    int n = readNumber("Size (10000, 25000, 50000, 100000): ");
    DynamicArray<Item> items;
    if (!loadItems(dataPath(n), items)) {
        cout << "Dataset not found." << endl;
        return;
    }
    delete lostFound;
    lostFound = new System();
    for (int i = 0; i < items.size(); i++) lostFound->insert(items[i]);
    cout << "Loaded " << items.size() << " records." << endl;
}

void addItem(System &lostFound) {
    Item item;
    item.id = lostFound.nextId;
    item.name = readLine("Name: ");
    item.category = readLine("Category: ");
    item.location = readLine("Location: ");
    item.date = readLine("Date (YYYY-MM-DD): ");
    item.status = readLine("Status (Lost/Found): ");
    if (item.name.empty() || item.category.empty() || item.location.empty()) {
        cout << "Name, category and location are required." << endl;
        return;
    }
    lostFound.insert(item);
    cout << "Added:" << endl;
    printItem(item);
}

void findItem(const System &lostFound) {
    string category = readLine("Category: ");
    int id = readNumber("Item ID: ");

    Timer t1;
    const Item *found = lostFound.array.find(category, id);
    double arrayMs = t1.ms();
    Timer t2;
    lostFound.bst.find(category, id);
    double bstMs = t2.ms();
    Timer t3;
    lostFound.avl.find(category, id);
    double avlMs = t3.ms();

    if (found) printItem(*found);
    else cout << "No such item." << endl;
    printTimes(arrayMs, bstMs, avlMs);
}

void searchGroup(const System &lostFound, bool byCategory) {
    string key = readLine(byCategory ? "Category: " : "Location: ");
    DynamicArray<const Item *> a, b, c;

    Timer t1;
    if (byCategory) lostFound.array.searchByCategory(key, a);
    else lostFound.array.searchByLocation(key, a);
    double arrayMs = t1.ms();
    Timer t2;
    if (byCategory) lostFound.bst.searchByCategory(key, b);
    else lostFound.bst.searchByLocation(key, b);
    double bstMs = t2.ms();
    Timer t3;
    if (byCategory) lostFound.avl.searchByCategory(key, c);
    else lostFound.avl.searchByLocation(key, c);
    double avlMs = t3.ms();

    cout << c.size() << " items found";
    if (c.size() > MAX_SHOWN) cout << ", first " << MAX_SHOWN << " shown";
    cout << ":" << endl;
    for (int i = 0; i < c.size() && i < MAX_SHOWN; i++) printItem(*c[i]);
    printTimes(arrayMs, bstMs, avlMs);
}

void showMenu() {
    cout << "\n=== Smart Lost and Found ===" << endl
         << "1. Load dataset" << endl
         << "2. Add item" << endl
         << "3. Find item by category and ID" << endl
         << "4. Search by category" << endl
         << "5. Search by location" << endl
         << "6. Show tree heights" << endl
         << "7. Run full benchmark" << endl
         << "0. Exit" << endl;
}

int main(int argc, char *argv[]) {
    // Used by the benchmark to measure one structure in its own process.
    if (argc == 4 && string(argv[1]) == "--memory") {
        string structure = argv[2];
        int n = atoi(argv[3]);
        bool ok = false;
        if (structure == "DynamicArray") ok = measureMemory<ArrayStore>(n);
        else if (structure == "BST") ok = measureMemory<BSTStore>(n);
        else if (structure == "AVL") ok = measureMemory<AVLStore>(n);
        return ok ? 0 : 1;
    }
    if (argc == 2 && string(argv[1]) == "--benchmark")
        return runBenchmark(argv[0]) ? 0 : 1;

    System *lostFound = new System();
    while (cin) {
        showMenu();
        string choice = readLine("Choice: ");
        if (choice == "0") break;
        else if (choice == "1") loadDataset(lostFound);
        else if (choice == "2") addItem(*lostFound);
        else if (choice == "3") findItem(*lostFound);
        else if (choice == "4") searchGroup(*lostFound, true);
        else if (choice == "5") searchGroup(*lostFound, false);
        else if (choice == "6")
            cout << "BST height: " << lostFound->bst.height()
                 << ", AVL height: " << lostFound->avl.height() << endl;
        else if (choice == "7") runBenchmark(argv[0]);
        else if (cin) cout << "Please choose 0 to 7." << endl;
    }
    delete lostFound;
    return 0;
}
