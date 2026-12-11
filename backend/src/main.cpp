#include "../include/Graph.h"

int main() {

    Graph g(false);

    g.addVertex(1);
    g.addVertex(2);
    g.addVertex(3);
    g.addVertex(4);

    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 10);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 2);

    cout << "Original Graph:" << endl;
    g.displayGraph();

    cout << "\nTotal Vertices: "
         << g.getVertexCount() << endl;

    cout << "Total Edges: "
         << g.getEdgeCount() << endl;

    cout << "\nUpdating edge (1, 2) to weight 15:" << endl;

    g.updateEdgeWeight(1, 2, 15);
    g.displayGraph();

    cout << "\nRemoving edge (1, 3):" << endl;

    g.removeEdge(1, 3);
    g.displayGraph();

    cout << "\nRemoving vertex 2:" << endl;

    g.removeVertex(2);
    g.displayGraph();

    cout << "\nTotal Vertices: "
         << g.getVertexCount() << endl;

    cout << "Total Edges: "
         << g.getEdgeCount() << endl;

    cout << boolalpha;

    cout << "\nDoes vertex 2 exist? "
         << g.hasVertex(2) << endl;

    cout << "Does edge (3, 4) exist? "
         << g.hasEdge(3, 4) << endl;

    return 0;
}