# Smart Lost and Found Item Retrieval System

Data Structures semester project (209111), Fall 2026, Institute of Space Technology.

## Problem

A campus lost and found office must add items and find them again quickly, by exact
item, by category or by location. This project solves that same problem with three data
structures written from scratch in C++ and compares them on up to 100,000 records.

| Structure | File | Role |
|---|---|---|
| Dynamic Array (linear scan) | `src/DynamicArray.h` | Baseline |
| Binary Search Tree | `src/BST.h` | Indexed, not balanced |
| AVL Tree | `src/AVL.h` | Indexed, self-balancing |

Each tree store keeps two trees: one ordered by (category, id), one by (location, id).

## Build and run

Needs g++ with C++17. Run every command from the project root (Windows PowerShell).

```
mkdir data
g++ -O2 -o generate_dataset.exe data_scripts/generate_dataset.cpp
.\generate_dataset.exe

g++ -std=c++17 -O2 -o main.exe src/main.cpp
.\main.exe               # interactive menu
.\main.exe --benchmark   # full benchmark, writes benchmarks/results.csv
```

Correctness tests (replace `array` with `bst` or `avl`):

```
g++ -std=c++17 -O2 -o test_array.exe src/test_array.cpp
.\test_array.exe
```

Charts (needs Python and matplotlib): `python data_scripts/plot_results.py`

## Results for 100,000 records

Intel Core i5-10210U, 16 GB RAM, Windows. Times in ms.

| Test | Dynamic Array | BST | AVL Tree |
|---|---:|---:|---:|
| Insert all, random order | **45.2** | 296.5 | 339.8 |
| Insert all, sorted IDs | **59.2** | 67,061.0 | 178.7 |
| 1,000 exact searches | 264.1 | 1.31 | **1.29** |
| 100 category searches | 142.0 | 191.2 | **123.7** |
| 100 location searches | 132.1 | 84.2 | **46.2** |
| 10,000 mixed operations | 3,315.9 | 1,208.0 | **819.6** |
| Peak RAM (MB) | **32.8** | 34.2 | 34.3 |

**Verdict:** the AVL tree is the best overall. The dynamic array is the worst for
retrieval. The BST matches the AVL tree on exact searches of random data but breaks down
when IDs arrive in order.

![Timing charts](benchmarks/time_plots.png)

## Folders

- `src/`: data structures, tests, benchmark and menu
- `data_scripts/`: dataset generator, plotting script and a 100-record sample
- `benchmarks/`: results and charts
- `report/`: technical report (PDF)
