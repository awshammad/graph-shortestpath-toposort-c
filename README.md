# Graph Toolkit in C: Campus Shortest Path + Course Topological Sort

## Overview
This is a **menu-driven C program** that works with two graphs:

1) **Campus Buildings Graph (weighted)**  
   - Loads building-to-building connections with distances from a file.  
   - Computes the **shortest distance** and prints the **shortest route** between two buildings (Dijkstra + Min-Heap).

2) **Courses Prerequisites Graph (directed)**  
   - Loads courses and prerequisites from a file.  
   - Sorts courses using **Topological Sort** (Kahn’s algorithm / in-degree method) and prints the ordered list.

---

## Program Menu
1. Load the two files  
2. Calculate the shortest distance between two buildings  
3. Print the shortest route between two buildings and the total distance  
4. Sort the courses using the topological sort  
5. Print the sorted courses  
6. Exit  

---

## Input Files

### 1) Buildings file: `input_buildings.txt`
Each line represents a connection in this format:
```
Building1#Building2#Distance
```
Example:
```txt
MainGate#Engineering#120
Engineering#Library#80
Library#Cafeteria#60
```

> Note: Distances are read as integers.

### 2) Courses file: `input_courses.txt`
Each line represents a course followed by its prerequisites:
```
Course#Prereq1#Prereq2#...
```

Example:
```txt
ENCS211#ENCS210
ENCS312#ENCS211#ENCS220
ENCS333#
```

---

## How to Run

### Compile
**Recommended (C compiler):**
```bash
gcc Project4.c -o Project4
```

If you get a compile error about `#include <cmath>` (because it’s a C++ header), use one of these:
- Replace `#include <cmath>` with `#include <math.h>` (or remove it if unused), then compile with `gcc`, **or**
- Compile as C++:
```bash
g++ Project4.c -o Project4
```

### Execute
- Windows:
```bash
Project4.exe
```
- Linux / macOS:
```bash
./Project4
```

Make sure **both** input files are in the same folder as the executable:
- `input_buildings.txt`
- `input_courses.txt`

---

## Output
- Shortest path results are printed to the console (distance + route).
- Course topological order is printed to the console after sorting.

---

## Files
- `Project4.c` — main source code
- `input_buildings.txt` — buildings graph input (required)
- `input_courses.txt` — courses prerequisite input (required)

---

## Notes
- If the course graph contains a cycle, topological sorting will fail (cycle / no valid ordering).
- Building names and course names are trimmed from extra spaces.

---

## Author
- Aws Hammad (1221697)
