# TravelPlanner-DSA

A C++ console application that demonstrates core data structures and 
algorithms through a practical hotel booking and route-planning scenario.

## Overview
Users can manage a list of hotels and a graph of travel destinations, 
then apply different algorithms to sort, search, optimize, and navigate 
that data.

## Algorithms Implemented
- **Bubble Sort** — sort hotels by price
- **Merge Sort** — sort hotels by rating
- **Binary Search** — find a hotel by name (after sorting)
- **0/1 Knapsack (DP)** — select the best combination of hotels within 
  a budget while meeting a minimum rating
- **Dijkstra's Algorithm** — shortest path between two destinations
- **Floyd-Warshall** — shortest paths between all destination pairs

## Features
- Modular design: separate modules for sorting, searching, budget 
  optimization, pathfinding, and file I/O
- Persistent storage: save/load hotel and route data to/from a text file
- Interactive menu-driven interface

## Tech Stack
C++ (STL: vector, map)

## How to Run
```bash
g++ main.cpp *.cpp -o planner
./planner
```

## Project Structure
| File | Responsibility |
|---|---|
| `Hotel.h` | Hotel data structure |
| `sort_controller.*` | Bubble sort & merge sort implementations |
| `search_engine.*` | Binary search on hotel names |
| `budget_optimizer.*` | Knapsack-based hotel selection |
| `path_finder.*` | Dijkstra & Floyd-Warshall on destination graph |
| `file_io.*` | Save/load data persistence |
