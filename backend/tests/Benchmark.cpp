#include "../include/Graph.h"
#include <chrono>
#include <random>

using namespace chrono;

int main() {

    Graph g(false);

    int vertices = 10000;
    int edges = 50000;

    mt19937 gen(42);

    uniform_int_distribution<int> nodeDist(0, vertices - 1);
    uniform_int_distribution<int> weightDist(1, 100);

    auto start = steady_clock::now();

    // Create vertices
    for (int i = 0; i < vertices; i++) {
        g.addVertex(i);
    }

    // Ensure graph is connected
    for (int i = 0; i < vertices - 1; i++) {
        g.addEdge(i, i + 1, weightDist(gen));
    }

    // Add random edges
    int edgeCount = g.getEdgeCount();

    while (edgeCount < edges) {

        int u = nodeDist(gen);
        int v = nodeDist(gen);

        if (u != v && g.addEdge(u, v, weightDist(gen))) {
            edgeCount++;
        }
    }

    auto end = steady_clock::now();

    cout << "Vertices: " << g.getVertexCount() << endl;
    cout << "Edges: " << g.getEdgeCount() << endl;

    cout << "Graph creation: "
         << duration<double, milli>(end - start).count()
         << " ms" << endl;

    // BFS benchmark
    start = steady_clock::now();

    auto bfs = g.BFS(0);

    end = steady_clock::now();

    cout << "BFS: "
         << duration<double, milli>(end - start).count()
         << " ms" << endl;

    // Dijkstra benchmark
    start = steady_clock::now();

    auto result = g.shortestPath(0, vertices - 1);

    end = steady_clock::now();

    cout << "Dijkstra: "
         << duration<double, milli>(end - start).count()
         << " ms" << endl;

    cout << "Shortest distance: "
         << result.first << endl;

    return 0;
}