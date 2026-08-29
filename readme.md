#  Graph-Based Movie Recommender Engine (C++)

> A high-performance, custom-built search and recommendation engine that suggests movies based on genre connectivity and actor relationships.


## 🚀 Project Overview
This project is an advanced demonstration of **Data Structures and Algorithms (DSA)**. Unlike standard applications that rely on pre-built libraries (STL), this engine implements core data structures **from scratch** to demonstrate manual memory management and deep algorithmic understanding.

It parses a dataset of movies, builds a relationship graph, and uses graph traversal algorithms to provide intelligent recommendations.

##   Key Engineering Features
*  **Zero STL Dependency:**
    * Vectors, Queues, and Lists are manually implemented using pointers and dynamic memory allocation.
* **AVL Tree (Self-Balancing):**
    * Implemented for **O(log n)** balanced searching of movie titles, ensuring consistent lookup speeds.
* **Graph Network (Adjacency List):**
    * Models relationships between movies. Uses **Breadth-First Search (BFS)** to find the "shortest path" of similarity between films.
* **Hash Table (Chaining):**
    * Custom chaining implementation for **O(1)** average-time lookups of Actor and Genre attributes.
* **Memory Management:**
    * Full manual control over heap memory with custom destructors to ensure **zero memory leaks**.

## ⚙️ Tech Stack
* **Language:** C++ (C++11/14 Standard)
* **Paradigm:** Object-Oriented Programming (OOP)
* **Optimization:** Pointer-based manipulation to minimize data copying.
* **Interface:** ANSI Color-coded CLI for a better user experience.

## 📊 Performance Analysis

| Operation | Data Structure | Time Complexity |
| :--- | :--- | :--- |
| **Search Title** | AVL Tree | **O(log N)** |
| **Search Actor** | Hash Table | **O(1) Avg** |
| **Recommendations** | Graph (BFS) | **O(V + E)** |
| **Insert Movie** | AVL + Hash | **O(log N)** |



## 🛠️ Build & Test

```bash
# Build the interactive CLI
make

# Build and run the unit test suite
make test

# Run with AddressSanitizer + UndefinedBehaviorSanitizer
make sanitize
```

## 🔧 Recent Engineering Improvements
- Added `~Movie()` and `~SystemManager()` destructors to eliminate heap leaks across actor/genre linked lists, movie records, and graph adjacency lists.
- Added strict vertex bounds checks across `MovieGraph` (`addEdge`, `recommendIds`, `shortestPathIds`) and replaced the fixed `path[100]` stack buffer with dynamic backtracking.
- Fixed signed-char hashing in `MovieHash::hashFunction` and added signed integer/double parsing and whitespace trimming in `Utils`.
- Added automated C++17 unit tests (`tests/test_engine.cpp`), a `Makefile`, and GitHub Actions ASan/UBSan CI.

## Author

**Arbaz**
* *BS Artificial Intelligence @ FAST NUCES*

