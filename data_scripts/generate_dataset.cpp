// generate_dataset.cpp
// Smart Lost and Found Item Retrieval System - synthetic dataset generator.
//
// Creates data/items_<N>.csv for N = 10k, 25k, 50k, 100k and a small
// 100-row sample that is kept in the repository.
//
// Run from the project root folder.

#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
using namespace std;

const int CATEGORY_COUNT = 8;
const int NAMES_PER_CATEGORY = 4;
const int LOCATION_COUNT = 20;
const int COLOR_COUNT = 8;

const string CATEGORIES[CATEGORY_COUNT] = {
    "Electronics", "Documents", "Bags", "Clothing",
    "Jewelry", "Keys", "Books", "Accessories"};

// Row i holds the item names that belong to CATEGORIES[i].
const string NAMES[CATEGORY_COUNT][NAMES_PER_CATEGORY] = {
    {"Mobile Phone", "Laptop", "Earbuds", "Calculator"},
    {"ID Card", "Passport", "Driving License", "Degree File"},
    {"Backpack", "Handbag", "Laptop Bag", "Wallet"},
    {"Jacket", "Shawl", "Cap", "Sweater"},
    {"Ring", "Necklace", "Bracelet", "Earrings"},
    {"House Keys", "Car Keys", "Bike Keys", "Locker Keys"},
    {"Textbook", "Notebook", "Novel", "Diary"},
    {"Umbrella", "Water Bottle", "Glasses", "Wrist Watch"}};

const string LOCATIONS[LOCATION_COUNT] = {
    "Library", "Cafeteria", "Main Gate", "Parking Area", "Auditorium",
    "Computer Lab", "Physics Lab", "Sports Ground", "Mosque", "Bus Stop",
    "Admin Block", "Block A", "Block B", "Block C", "Girls Hostel",
    "Boys Hostel", "Medical Center", "Gymnasium", "Exam Hall", "Garden"};

const string COLORS[COLOR_COUNT] = {
    "Black", "White", "Blue", "Red", "Green", "Brown", "Grey", "Silver"};

// Random index from 0 to limit - 1.
int pick(mt19937 &rng, int limit) {
    return rng() % limit;
}

// Random date in 2026. Days stop at 28 so every month is valid.
string randomDate(mt19937 &rng) {
    int month = pick(rng, 12) + 1;
    int day = pick(rng, 28) + 1;
    char text[32];
    snprintf(text, sizeof(text), "2026-%02d-%02d", month, day);
    return text;
}

bool generateFile(const string &path, int n) {
    ofstream file(path);
    if (!file) {
        cout << "ERROR: could not create " << path
             << " (does the folder exist?)" << endl;
        return false;
    }

    // Fixed seed: the same dataset is produced on every run.
    mt19937 rng(2026);

    // Unique IDs 1..n, shuffled (Fisher-Yates) so they arrive in random order.
    int *ids = new int[n];
    for (int i = 0; i < n; i++) ids[i] = i + 1;
    for (int i = n - 1; i > 0; i--) {
        int j = pick(rng, i + 1);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    file << "itemID,name,category,location,date,status\n";
    for (int i = 0; i < n; i++) {
        int c = pick(rng, CATEGORY_COUNT);
        string color = COLORS[pick(rng, COLOR_COUNT)];
        string name = NAMES[c][pick(rng, NAMES_PER_CATEGORY)];
        string location = LOCATIONS[pick(rng, LOCATION_COUNT)];
        string date = randomDate(rng);
        string status = pick(rng, 2) == 0 ? "Lost" : "Found";

        file << ids[i] << ',' << color << ' ' << name << ','
             << CATEGORIES[c] << ',' << location << ','
             << date << ',' << status << '\n';
    }

    delete[] ids;
    cout << "Created " << path << " with " << n << " records" << endl;
    return true;
}

int main() {
    bool ok = generateFile("data_scripts/sample_items.csv", 100);

    int sizes[4] = {10000, 25000, 50000, 100000};
    for (int i = 0; i < 4; i++) {
        string path = "data/items_" + to_string(sizes[i]) + ".csv";
        ok = generateFile(path, sizes[i]) && ok;
    }
    return ok ? 0 : 1;
}