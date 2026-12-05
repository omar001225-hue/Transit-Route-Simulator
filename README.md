# Dijkstra Pathfinder CLI

A C++ command-line implementation of **Dijkstra’s shortest-path algorithm**, built with a custom Min-Heap.

The program takes a weighted graph and a starting node, then calculates the shortest distance from that source to every other node. It also reconstructs and displays the actual path to each reachable destination.

This project implements the Min-Heap manually instead of using C++'s built-in `priority_queue`, making the heap operations and their role in Dijkstra’s algorithm visible in the code.

## Features

- **Shortest-path calculation:** Finds the minimum distance from one source node to every other reachable node.
- **Custom Min-Heap:** Implements heap insertion, upward adjustment, downward adjustment, and minimum extraction.
- **Path reconstruction:** Stores each node's predecessor and rebuilds the route to each destination.
- **Unreachable-node handling:** Reports when no path exists between the source and a node.
- **Undirected graph by default:** Each entered edge is added in both directions. A small code change enables directed graphs.
- **Command-line input:** Enter the graph and source node when the program runs.

## How it works

Dijkstra’s algorithm is a greedy algorithm for finding shortest paths in a graph with **non-negative edge weights**.

Starting from the source node, it repeatedly selects the unvisited node with the smallest known distance. It then checks that node's neighbors to see whether reaching them through the current node would produce a shorter route.

This check is called **edge relaxation**.

### Algorithm flow

1. Set every node's distance to infinity and its parent to `-1`.
2. Set the source node's distance to `0`.
3. Insert the source into the Min-Heap.
4. Extract the node with the smallest distance.
5. Skip it if it has already been processed; otherwise, mark it as visited.
6. Check its neighbors. If a shorter route is found, update the neighbor's distance and parent, then insert the updated distance into the heap.
7. Continue until the heap is empty.
8. Print the shortest distances and reconstruct the paths using the parent array.

## Data structures and implementation

| Data structure | Purpose |
| --- | --- |
| `graph[100][100]` | Stores the weighted adjacency matrix |
| `shortest_dist[]` | Stores the best-known distance from the source |
| `visited[]` | Tracks nodes whose shortest distance has been finalized |
| `parent_node[]` | Stores the previous node on each shortest path |
| `MinHeap` | Stores nodes ordered by their current distance |

### Custom Min-Heap

The heap is implemented using an array of `HeapNode` elements. Each element stores a node ID and its distance.

| Function | Purpose |
| --- | --- |
| `insertIntoHeap()` | Adds a node and restores the heap property |
| `moveUp()` | Moves an inserted element towards the root when necessary |
| `removeMin()` | Removes and returns the element with the smallest distance |
| `moveDown()` | Restores the heap property after removing the root |
| `swapNodes()` | Swaps two heap elements |

The algorithm may insert a node more than once when a shorter distance is discovered. The `visited[]` check prevents an already-finalized node from being processed again.

### Mapping the algorithm to the code

| Dijkstra concept | Implementation |
| --- | --- |
| Graph | `graph[][]` |
| Distance from source | `shortest_dist[]` |
| Infinity | `big_number` (`1000000000`) |
| Greedy selection | `removeMin()` |
| Edge relaxation | `new_distance < shortest_dist[v]` in `runDijkstra()` |
| Finalized nodes | `visited[]` |
| Previous node in a path | `parent_node[]` |
| Path reconstruction | `printPath()` |

## Getting started

### Requirements

- A C++ compiler such as **g++**
- A terminal or command prompt

### 1. Clone the repository

```bash
git clone https://github.com/omar001225-hue/dijkstra-pathfinder.git
cd dijkstra-pathfinder
```

### 2. Compile

```bash
g++ -std=c++17 -Wall -Wextra Dijkstra-Pathfinder-CLI.cpp -o dijkstra
```

### 3. Run

On Linux or macOS:

```bash
./dijkstra
```

On Windows:

```powershell
.\dijkstra.exe
```

## Input format

The program asks for:

1. Number of nodes
2. Number of edges
3. Each edge in the format `from_node to_node weight`
4. The starting node

Nodes are represented by integer IDs, starting from `0`.

For example, an edge entered as:

```text
0 1 4
```

connects node `0` to node `1` with a weight of `4`.

The current implementation treats edges as **undirected**.

## Example

Consider this graph:

```text
       4
  0 ------- 1
  |       / |
1 |    2/   | 1
  |   /     |
  2 ------- 3
       5     \
              \ 3
               4
```

Example input:

```text
5
6
0 1 4
0 2 1
2 1 2
1 3 1
2 3 5
3 4 3
0
```

The final `0` is the starting node.

### Expected result

```text
Shortest distances from node 0

Node 0 -> Distance : 0
Node 1 -> Distance : 3
Node 2 -> Distance : 1
Node 3 -> Distance : 4
Node 4 -> Distance : 7
```

The program also prints the paths:

```text
Path : 0 -> 2 -> 1   (Total cost: 3)
Path : 0 -> 2        (Total cost: 1)
Path : 0 -> 2 -> 1 -> 3   (Total cost: 4)
Path : 0 -> 2 -> 1 -> 3 -> 4   (Total cost: 7)
```

## Directed vs. undirected graphs

By default, every edge is inserted in both directions in `main()`:

```cpp
graph[u][v] = weight;
graph[v][u] = weight;
```

To use a **directed graph**, remove or comment out the second assignment:

```cpp
graph[u][v] = weight;
// graph[v][u] = weight;
```

## Current limitations

- The graph uses fixed-size arrays, with a maximum of **100 nodes**.
- The Min-Heap has a fixed capacity of **10,000 entries**.
- The graph is stored as an adjacency matrix. A weight of `0` represents no edge, so zero-weight edges cannot be represented.
- Dijkstra’s algorithm requires non-negative edge weights. Negative weights are not supported.
- The program expects valid node IDs and input values; comprehensive input validation is not implemented.

## What this project demonstrates

- Graph representation using an adjacency matrix
- Dijkstra’s greedy shortest-path algorithm
- Manual implementation of a Min-Heap
- Heap operations and priority-based processing
- Edge relaxation and distance updates
- Parent tracking and path reconstruction
- C++ arrays, structures, functions, and command-line input

---

**Language:** C++  
**Project type:** Command-line application  
**Core algorithm:** Dijkstra’s shortest-path algorithm  
**Priority structure:** Custom Min-Heap
