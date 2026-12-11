#include "../include/Graph.h"
#include <cassert>

int main() {

    Graph g(false);

    // Vertex insertion
    assert(g.addVertex(1));
    assert(g.addVertex(2));
    assert(g.addVertex(3));
    assert(g.addVertex(4));

    // Duplicate vertex
    assert(!g.addVertex(1));

    // Edge insertion
    assert(g.addEdge(1, 2, 5));
    assert(g.addEdge(1, 3, 10));
    assert(g.addEdge(2, 4, 3));
    assert(g.addEdge(3, 4, 2));

    // Duplicate edge
    assert(!g.addEdge(1, 2, 5));

    // Negative weight
    assert(!g.addEdge(2, 3, -5));

    // Graph statistics
    assert(g.getVertexCount() == 4);
    assert(g.getEdgeCount() == 4);

    // Traversals
    assert(g.BFS(1).size() == 4);
    assert(g.DFS(1).size() == 4);

    // Shortest path
    auto result = g.shortestPath(1, 4);

    assert(result.first == 8);

    vector<int> expected = {1, 2, 4};

    assert(result.second == expected);

    // Connectivity and cycle detection
    assert(g.isConnected());
    assert(g.hasCycle());

    // Network failure
    assert(g.removeEdge(2, 4));

    result = g.shortestPath(1, 4);

    assert(result.first == 12);
    assert(!g.hasCycle());

    // Weight modification
    assert(g.updateEdgeWeight(1, 3, 20));

    result = g.shortestPath(1, 4);

    assert(result.first == 22);

    // Disconnect destination
    assert(g.removeEdge(3, 4));

    assert(!g.isConnected());
    assert(!g.isReachable(1, 4));
    assert(g.connectedComponents().size() == 2);

    result = g.shortestPath(1, 4);

    assert(result.first == -1);

    // Isolated vertices
    assert(g.getIsolatedVertices().size() == 1);

    // Vertex deletion
    assert(g.removeVertex(4));
    assert(g.getVertexCount() == 3);

    cout << "All graph tests passed successfully!" << endl;

    return 0;
}