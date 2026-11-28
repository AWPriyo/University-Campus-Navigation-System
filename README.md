# University Campus Navigation and Network Optimization System

## Project Overview

The University Campus Navigation and Network Optimization System is a C++17-based academic project inspired by East West University.

This project demonstrates the practical applications of graph algorithms, greedy techniques, and divide-and-conquer strategies to solve campus navigation, cable network optimization, and distance-based location sorting problems.

The system represents seven campus locations using a weighted undirected graph and provides an interactive console-based interface.

## Project Objectives

- Find the shortest path between campus locations.
- Design an optimal campus cable network.
- Minimize the total required fiber cable length.
- Sort campus locations based on calculated shortest distances.
- Demonstrate practical applications of graph algorithms.
- Improve problem-solving skills using C++.

## Campus Locations

| Location ID | Location Name |
|-------------|---------------|
| 0 | Main Gate |
| 1 | Cafeteria |
| 2 | Central Library |
| 3 | CSE Labs |
| 4 | Admission Office |
| 5 | Playground |
| 6 | Auditorium |

## Algorithms Used

| Algorithm | Approach | Application |
|-----------|----------|-------------|
| Dijkstra's Algorithm | Greedy | Shortest Path Finding |
| Prim's Algorithm | Greedy | Minimum Spanning Tree |
| Quick Sort | Divide and Conquer | Distance-Based Sorting |

### Dijkstra's Algorithm

Dijkstra's Algorithm calculates the shortest distance between campus locations. It also reconstructs the complete navigation path and displays individual connection distances.

### Prim's Algorithm

Prim's Algorithm generates a Minimum Spanning Tree (MST) to connect all campus locations while minimizing the total required cable length.

### Quick Sort Algorithm

Quick Sort arranges campus locations in ascending order based on the shortest distances calculated by Dijkstra's Algorithm.

## Algorithm Complexity

| Algorithm | Time Complexity |
|-----------|-----------------|
| Dijkstra's Algorithm | O(V²) |
| Prim's Algorithm | O(V²) |
| Quick Sort - Best Case | O(n log n) |
| Quick Sort - Average Case | O(n log n) |
| Quick Sort - Worst Case | O(n²) |

Here, V represents the number of vertices and n represents the number of sorting elements.

## Key Features

- 500 lines of C++ source code
- Interactive menu-driven interface
- Shortest path calculation
- Complete route reconstruction
- Minimum spanning tree generation
- Cable network optimization
- Distance-based location sorting
- All shortest distances from a selected location
- Direct campus connection display
- Adjacency matrix visualization
- Algorithm information and complexity display
- Input validation and error handling
- Graph consistency validation
- Disconnected graph detection

## System Menu

```text
===== EAST WEST UNIVERSITY NAVIGATOR =====

1. Find shortest path (Dijkstra)
2. Plan optimal cable network (Prim)
3. Sort locations from Main Gate (Quick Sort)
4. Show all shortest distances from a selected location
5. Show direct campus connections
6. Display adjacency matrix
7. Show algorithm information
8. Exit system
```

## Technologies Used

- C++17
- Standard Template Library (STL)
- Visual Studio Code
- GCC / MinGW Compiler
- Graph Data Structure
- Adjacency Matrix
- Vectors
- Structures
- Recursion
- Greedy Algorithms
- Divide and Conquer

## System Workflow

1. Start the system.
2. Validate the campus graph.
3. Display the main menu.
4. Receive user input.
5. Select the corresponding algorithm.
6. Process the campus graph.
7. Calculate and display the result.
8. Return to the main menu.
9. Exit the system when requested.

## Project Results

| Parameter | Result |
|-----------|--------|
| Total Campus Locations | 7 |
| Total Direct Connections | 10 |
| Source Code Lines | 500 |
| Implemented Algorithms | 3 |
| Menu Options | 8 |
| Shortest Path from Main Gate to Auditorium | 455 meters |
| Minimum Required Fiber Cable | 550 meters |
| Minimum Spanning Tree Edges | 6 |

### Shortest Path Result

**Source:** Main Gate

**Destination:** Auditorium

**Total Distance:** 455 meters

```text
Main Gate
    |
Cafeteria
    |
Central Library
    |
Admission Office
    |
Playground
    |
Auditorium
```

### Minimum Spanning Tree Result

| Source | Destination | Distance |
|--------|-------------|----------|
| Main Gate | Cafeteria | 60 m |
| Cafeteria | Central Library | 75 m |
| Central Library | CSE Labs | 95 m |
| Central Library | Admission Office | 110 m |
| Admission Office | Playground | 50 m |
| Playground | Auditorium | 160 m |

**Total Required Fiber Cable: 550 meters**

### Quick Sort Result

Locations sorted by shortest distance from Main Gate:

| Rank | Location | Distance |
|------|----------|----------|
| 1 | Cafeteria | 60 m |
| 2 | Central Library | 135 m |
| 3 | CSE Labs | 230 m |
| 4 | Admission Office | 245 m |
| 5 | Playground | 295 m |
| 6 | Auditorium | 455 m |

## Project Structure

```text
University-Campus-Navigation-System/
│
├── Algo_Project_500.cpp
└── README.md
```

## How to Run

### Method 1: Using Visual Studio Code

1. Install Visual Studio Code.
2. Install the Microsoft C/C++ extension.
3. Install and configure the MinGW C++ compiler.
4. Download or clone this repository.
5. Open the project folder in VS Code.
6. Open the Algo_Project_500.cpp file.
7. Click the Run button in the top-right corner.
8. Select Run C/C++ File.
9. Choose the g++ compiler if prompted.
10. Select an option from the system menu.

### Method 2: Using Terminal

Compile the source code:

```bash
g++ -std=c++17 Algo_Project_500.cpp -o navigator
```

Run on Windows PowerShell:

```powershell
.\navigator.exe
```

Run on Linux or macOS:

```bash
./navigator
```

## Applications

- University campus navigation
- Shortest path planning
- Campus cable network design
- Graph-based problem-solving
- Distance-based location ranking
- Educational demonstrations of graph algorithms

## Learning Outcomes

Through this project, I gained practical knowledge of:

- Algorithm design and implementation
- Graph theory and weighted graphs
- Greedy algorithm techniques
- Divide and conquer strategies
- Minimum spanning trees
- Shortest path calculation
- Recursion and sorting algorithms
- Time complexity analysis
- C++ programming
- Input validation and error handling

## Limitations

- Campus locations and distances are predefined.
- Distances are simulated for academic purposes.
- The system uses a console-based interface.
- Real-time GPS navigation is not available.
- Cable optimization considers distance rather than actual installation costs.

## Future Improvements

- Graphical User Interface (GUI)
- Interactive campus map
- Dynamic location management
- Real-world campus distance integration
- GPS-based navigation
- Visual representation of graph algorithms
- Database integration
- Web-based navigation system
- Mobile application development

## Conclusion

The University Campus Navigation and Network Optimization System demonstrates the practical use of Dijkstra's Algorithm, Prim's Algorithm, and Quick Sort in a single application.

The project successfully combines shortest path finding, minimum spanning tree generation, and distance-based sorting using C++ and graph data structures.

It provides a practical understanding of fundamental algorithms and their potential applications in real-world problem-solving.

## Institution

East West University

## Department

Department of Computer Science and Engineering (CSE)

## Project Type

Academic Algorithm Project

## Programming Language

C++17
