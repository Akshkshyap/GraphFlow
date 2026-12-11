#include "../include/Graph.h"

void printComponents(const Graph& g) {

    auto components = g.connectedComponents();

    cout << "Total components: "
         << components.size() << endl;

    for (size_t i = 0; i < components.size(); i++) {

        cout << "Component " << i + 1 << ": ";

        for (int vertex : components[i]) {
            cout << vertex << " ";
        }

        cout << endl;
    }
}

void printIsolatedVertices(const Graph& g) {

    cout << "Isolated vertices: ";

    for (int vertex : g.getIsolatedVertices()) {
        cout << vertex << " ";
    }

    cout << endl;
}

int main() {

    Graph g(false);

    for (int i = 1; i <= 6; i++) {
        g.addVertex(i);
    }

    g.addEdge(1, 2, 5);
    g.addEdge(2, 3, 4);
    g.addEdge(3, 1, 2);
    g.addEdge(3, 4, 7);
    g.addEdge(4, 5, 3);
    g.addEdge(5, 6, 6);

    cout << boolalpha;

    cout << "Original Graph:" << endl;
    g.displayGraph();

    cout << "\nContains cycle: "
         << g.hasCycle() << endl;

    cout << "Is connected: "
         << g.isConnected() << endl;

    cout << "Can 1 reach 6: "
         << g.isReachable(1, 6) << endl;

    printComponents(g);

    // Remove an edge to break the cycle
    cout << "\nRemoving edge (1, 3)..." << endl;

    g.removeEdge(1, 3);

    cout << "Contains cycle: "
         << g.hasCycle() << endl;

    cout << "Is connected: "
         << g.isConnected() << endl;

    // Simulate a network failure
    cout << "\nRemoving edge (3, 4)..." << endl;

    g.removeEdge(3, 4);

    cout << "Is connected: "
         << g.isConnected() << endl;

    cout << "Can 1 reach 6: "
         << g.isReachable(1, 6) << endl;

    printComponents(g);

    // Isolate a vertex
    cout << "\nRemoving edge (5, 6)..." << endl;

    g.removeEdge(5, 6);

    printComponents(g);

    printIsolatedVertices(g);

    cout << "\nTesting directed graph:" << endl;

    Graph dg(true);

    dg.addVertex(1);
    dg.addVertex(2);
    dg.addVertex(3);

    dg.addEdge(1, 2);
    dg.addEdge(2, 3);

    cout << "Contains cycle: "
        << dg.hasCycle() << endl;

    dg.addEdge(3, 1);

    cout << "After adding edge (3, 1): "
        << dg.hasCycle() << endl;

    dg.removeEdge(3, 1);

    cout << "After removing edge (3, 1): "
        << dg.hasCycle() << endl;
    return 0;
}