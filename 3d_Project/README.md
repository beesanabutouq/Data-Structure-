# Shortest Path Between Cities (BFS vs. Dijkstra)

**Course:** COMP2421 – Data Structures and Algorithms · Language: **C**

A console program that models a road map as a **weighted, undirected graph** and finds the route between two cities using two algorithms, then compares them:

- **BFS** – finds the path with the fewest number of edges (cities passed), ignoring distances.
- **Dijkstra** – finds the path with the smallest total distance in km.

For a chosen source city, both algorithms are executed and timed, and the path and total distance to any destination city can be printed and saved to a file.

## Data Structures Used

| Structure | Used for |
|-----------|----------|
| **Graph as adjacency lists** | Each city is a vertex with a linked list of edges (destination, distance). Roads are stored in both directions since the graph is undirected. Up to 60 cities. |
| **Queue (array-based)** | The BFS frontier. |
| **Arrays** | `dist`, `parent` and `visited` arrays used by BFS and Dijkstra; parent arrays are followed backwards to rebuild the path. |
| **Singly linked list** | The edge list of each vertex. |

## Features

1. **Load cities** from `cities.txt` and build the graph
2. **Enter source city** – runs BFS and Dijkstra and prints the execution time of each
3. **Enter destination city** – prints the route and the distance of each leg plus the total distance, for both BFS and Dijkstra
4. **Exit** – asks for a destination and saves both routes to `shortest_path.txt`

## Input File Format

`cities.txt` – one road per line: `City1#City2#Distance` (distance in km, undirected):

```
Ramallah#Jerusalem#16
Jerusalem#Bethlehem#10
Bethlehem#Hebron#30
```

Cities are created automatically the first time they appear. Place the file in the same folder as the program.

## Output

Example for source *Ramallah* and destination *Hebron*:

```
===== Dijkstra Result =====
Path with distances:
Ramallah -> Jerusalem : 16 km
Jerusalem -> Bethlehem : 10 km
Bethlehem -> Hebron : 30 km
Total distance: 56 km
```

On exit, the BFS and Dijkstra routes are written to `shortest_path.txt`.

## How to Run

```bash
gcc main.c -o shortest_path
./shortest_path        # on Windows: shortest_path.exe
```

Use option **1** first, then **2**, then **3**.

## Project Structure

```
project3-shortest-path-cities/
├── README.md
├── main.c
└── cities.txt        # input data
```

## Author
**Beesan Abutouq** – 1230819
