# GraphFlow — Dynamic Graph & Network Routing Simulator

GraphFlow is an interactive full-stack application for
visualizing, modifying and analyzing weighted graphs.

It combines a C++ graph engine with a React-based
visualization dashboard and a REST API built using Crow.

## Features

- Dynamic vertex insertion and deletion
- Dynamic edge insertion and deletion
- Edge weight modification
- BFS and DFS traversal
- Dijkstra shortest path reconstruction
- Cycle detection
- Connected components analysis
- Isolated vertex detection
- Interactive graph visualization
- Network failure and alternative route simulation
- Automated graph testing

## Technology Stack

### Backend

- C++17
- Crow REST API
- CMake
- Standard Template Library

### Frontend

- React.js
- Vite
- Cytoscape.js
- CSS

## Architecture

```text
React Frontend
      |
      | REST API / JSON
      |
Crow HTTP Server
      |
C++ Graph Engine
      |
Graph Algorithms
```

## Screenshots

### Interactive Dashboard

![Dashboard](docs/screenshots/dashboard.png)

### Shortest Path Visualization

![Shortest Path](docs/screenshots/shortest-path.png)

### Network Failure Simulation

![Network Failure](docs/screenshots/network-failure.png)

## Algorithm Complexity

| Operation | Time Complexity |
|-----------|-----------------|
| Add Vertex | O(1) average |
| Add Edge | O(1) average |
| Remove Edge | O(1) average |
| Update Weight | O(1) average |
| Remove Vertex | O(V) average |
| BFS | O(V + E) |
| DFS | O(V + E) |
| Dijkstra | O((V + E) log V) |
| Cycle Detection | O(V + E) |
| Connected Components | O(V + E) |

## Installation

### Prerequisites

- C++17 compatible compiler
- CMake
- Crow C++ framework
- Asio
- Compatible Node.js and npm versions

Install Crow before configuring the backend.

### Backend

```bash
cmake -S . -B build
cmake --build build
./build/server
```

### Frontend

```bash
cd frontend
npm install
npm run dev
```

Open the local address displayed by Vite.

## Testing

```bash
ctest --test-dir build --output-on-failure
```

## Use Cases

- Network topology analysis
- Alternative route identification
- Network link failure simulation
- Graph connectivity analysis
- Interactive graph algorithm learning

## Current Limitations

- The web application supports undirected weighted graphs.
- Graph data is stored in memory.
- Shortest paths are recalculated on user request.
- Edge weights must be non-negative.

## Future Improvements

- Directed graph visualization
- Persistent graph storage
- Automatic route recalculation
- Sequential traversal animation
- Graph import and export