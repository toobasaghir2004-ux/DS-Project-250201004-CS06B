// Benchmark.h - times the three stores on the same data and operations.
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include "AVL.h"
#include "BST.h"
#include "DynamicArray.h"
#include "Item.h"

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#endif

const int FIND_COUNT = 1000;     // exact searches (category + id)
const int SEARCH_COUNT = 100;    // category searches, and location searches
const int MIXED_COUNT = 10000;   // mixed operations in the stress test
const int REPEATS = 3;           // timings are the median of 3 runs
const std::string RESULTS_FILE = "benchmarks/results.csv";
const std::string MEMORY_FILE = "benchmarks/memory_tmp.txt";

struct Result {
    std::string structure;
    int n = 0;
    double insertRandom = 0;
    double insertSorted = 0;
    double find = 0;
    double category = 0;
    double location = 0;
    double mixed = 0;
    double ramMB = -1;
    int heightRandom = 0;
    int heightSorted = 0;
};

class Timer {
    std::chrono::steady_clock::time_point start;

public:
    Timer() : start(std::chrono::steady_clock::now()) {}
    double ms() const {
        return std::chrono::duration<double, std::milli>(
                   std::chrono::steady_clock::now() - start).count();
    }
};

// The total of all results goes here so the compiler cannot skip any work.
inline long long &workDone() {
    static long long total = 0;
    return total;
}

inline double median(double a, double b, double c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

// An array has no height, so it reports 0.
inline int heightOfStore(const ArrayStore &) { return 0; }
inline int heightOfStore(const BSTStore &s) { return s.height(); }
inline int heightOfStore(const AVLStore &s) { return s.height(); }

inline std::string dataPath(int n) {
    return "data/items_" + std::to_string(n) + ".csv";
}

// ---------- memory ----------

// Highest RAM use of this process so far, in MB. Returns -1 if unknown.
inline double peakRamMB() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS info;
    if (!K32GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info)))
        return -1;
    return info.PeakWorkingSetSize / (1024.0 * 1024.0);
#else
    std::ifstream file("/proc/self/status");
    std::string word;
    while (file >> word) {
        if (word == "VmHWM:") {
            double kb;
            file >> kb;
            return kb / 1024.0;
        }
    }
    return -1;
#endif
}

// Builds one store straight from the file and saves the RAM it added.
template <typename Store>
bool measureMemory(int n) {
    std::ifstream file(dataPath(n));
    if (!file) return false;
    std::string line;
    std::getline(file, line);

    double before = peakRamMB();
    Store store;
    while (std::getline(file, line)) {
        Item item;
        if (parseItem(line, item)) store.insert(item);
    }
    double after = peakRamMB();
    if (before < 0 || after < 0) return false;

    std::ofstream out(MEMORY_FILE);
    out << after - before;
    return store.size() > 0;
}

// Runs this program again as a new process, so memory left over from other
// structures is not counted.
inline double memoryInNewProcess(const std::string &program,
                                 const std::string &structure, int n) {
    std::remove(MEMORY_FILE.c_str());
    std::string command = "\"" + program + "\" --memory " + structure + " " +
                          std::to_string(n);
#ifdef _WIN32
    command = "\"" + command + "\"";  // cmd.exe removes the outer quotes
#endif
    if (std::system(command.c_str()) != 0) return -1;

    double mb = -1;
    {
        std::ifstream in(MEMORY_FILE);
        if (!(in >> mb)) mb = -1;
    }
    std::remove(MEMORY_FILE.c_str());
    return mb;
}

// ---------- timing ----------

template <typename Store>
double timeFind(const Store &store, const DynamicArray<Item> &items) {
    std::mt19937 rng(1);
    Timer timer;
    for (int i = 0; i < FIND_COUNT; i++) {
        const Item &target = items[rng() % items.size()];
        if (store.find(target.category, target.id)) workDone()++;
    }
    return timer.ms();
}

template <typename Store>
double timeCategory(const Store &store, const DynamicArray<Item> &items) {
    std::mt19937 rng(2);
    DynamicArray<const Item *> results;
    Timer timer;
    for (int i = 0; i < SEARCH_COUNT; i++) {
        results.clear();
        store.searchByCategory(items[rng() % items.size()].category, results);
        workDone() += results.size();
    }
    return timer.ms();
}

template <typename Store>
double timeLocation(const Store &store, const DynamicArray<Item> &items) {
    std::mt19937 rng(3);
    DynamicArray<const Item *> results;
    Timer timer;
    for (int i = 0; i < SEARCH_COUNT; i++) {
        results.clear();
        store.searchByLocation(items[rng() % items.size()].location, results);
        workDone() += results.size();
    }
    return timer.ms();
}

// Stress test: 60% exact search, 30% insert, 5% category, 5% location.
template <typename Store>
double timeMixed(Store &store, const DynamicArray<Item> &items) {
    std::mt19937 rng(4);
    DynamicArray<const Item *> results;
    int nextId = items.size() + 1;
    Timer timer;
    for (int i = 0; i < MIXED_COUNT; i++) {
        int action = rng() % 100;
        const Item &picked = items[rng() % items.size()];
        if (action < 60) {
            if (store.find(picked.category, picked.id)) workDone()++;
        } else if (action < 90) {
            Item fresh = picked;
            fresh.id = nextId++;
            store.insert(fresh);
        } else {
            results.clear();
            if (action < 95) store.searchByCategory(picked.category, results);
            else store.searchByLocation(picked.location, results);
            workDone() += results.size();
        }
    }
    return timer.ms();
}

template <typename Store>
Result benchmarkStore(const std::string &name, const DynamicArray<Item> &items,
                      const DynamicArray<const Item *> &sorted) {
    Result result;
    result.structure = name;
    result.n = items.size();

    double random[REPEATS], find[REPEATS];
    double category[REPEATS], location[REPEATS], mixed[REPEATS];

    for (int run = 0; run < REPEATS; run++) {
        Store store;
        Timer timer;
        for (int i = 0; i < items.size(); i++) store.insert(items[i]);
        random[run] = timer.ms();
        result.heightRandom = heightOfStore(store);

        find[run] = timeFind(store, items);
        category[run] = timeCategory(store, items);
        location[run] = timeLocation(store, items);
        mixed[run] = timeMixed(store, items);  // last: it adds items
    }

    // Run once only: this is very slow for the plain BST.
    Store sortedStore;
    Timer timer;
    for (int i = 0; i < sorted.size(); i++) sortedStore.insert(*sorted[i]);
    result.insertSorted = timer.ms();
    result.heightSorted = heightOfStore(sortedStore);

    result.insertRandom = median(random[0], random[1], random[2]);
    result.find = median(find[0], find[1], find[2]);
    result.category = median(category[0], category[1], category[2]);
    result.location = median(location[0], location[1], location[2]);
    result.mixed = median(mixed[0], mixed[1], mixed[2]);
    return result;
}

// ---------- output ----------

inline void printHeader() {
    std::cout << std::left << std::setw(14) << "Structure" << std::right
              << std::setw(11) << "InsRandom" << std::setw(11) << "InsSorted"
              << std::setw(10) << "Find" << std::setw(10) << "Category"
              << std::setw(10) << "Location" << std::setw(11) << "Mixed"
              << std::setw(9) << "RAM MB" << std::endl;
}

inline void printResult(const Result &r) {
    std::cout << std::left << std::setw(14) << r.structure << std::right
              << std::fixed << std::setprecision(2)
              << std::setw(11) << r.insertRandom
              << std::setw(11) << r.insertSorted << std::setw(10) << r.find
              << std::setw(10) << r.category << std::setw(10) << r.location
              << std::setw(11) << r.mixed << std::setw(9) << r.ramMB
              << std::endl;
}

inline void saveResult(std::ofstream &csv, const Result &r) {
    csv << r.structure << ',' << r.n << ',' << r.insertRandom << ','
        << r.insertSorted << ',' << r.find << ',' << r.category << ','
        << r.location << ',' << r.mixed << ',' << r.ramMB << ','
        << r.heightRandom << ',' << r.heightSorted << '\n';
}

inline bool runBenchmark(const std::string &program) {
    std::ofstream csv(RESULTS_FILE);
    if (!csv) {
        std::cout << "ERROR: cannot write " << RESULTS_FILE << std::endl;
        return false;
    }
    csv << "structure,n,insert_random_ms,insert_sorted_ms,find_1000_ms,"
           "category_100_ms,location_100_ms,mixed_10000_ms,peak_ram_mb,"
           "height_random,height_sorted\n";

    std::cout << "All times are in ms (median of " << REPEATS << " runs;"
              << " sorted insert is 1 run)." << std::endl;
    int sizes[4] = {10000, 25000, 50000, 100000};
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        DynamicArray<Item> items;
        if (!loadItems(dataPath(n), items) || items.size() != n) {
            std::cout << "ERROR: " << dataPath(n)
                      << " is missing. Run generate_dataset first."
                      << std::endl;
            return false;
        }

        // Ids are 1..n, so each item's sorted position is id - 1.
        DynamicArray<const Item *> sorted;
        for (int i = 0; i < n; i++) sorted.add(nullptr);
        for (int i = 0; i < n; i++) sorted[items[i].id - 1] = &items[i];

        std::cout << "\nN = " << n << std::endl;
        printHeader();

        Result r = benchmarkStore<ArrayStore>("DynamicArray", items, sorted);
        r.ramMB = memoryInNewProcess(program, r.structure, n);
        printResult(r);
        saveResult(csv, r);

        r = benchmarkStore<BSTStore>("BST", items, sorted);
        r.ramMB = memoryInNewProcess(program, r.structure, n);
        printResult(r);
        saveResult(csv, r);

        r = benchmarkStore<AVLStore>("AVL", items, sorted);
        r.ramMB = memoryInNewProcess(program, r.structure, n);
        printResult(r);
        saveResult(csv, r);
    }
    std::cout << "\nSaved to " << RESULTS_FILE << " (check value "
              << workDone() << ")" << std::endl;
    return true;
}

#endif
