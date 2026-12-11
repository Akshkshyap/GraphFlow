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

    cout << "Graph Adjacency List:" << endl;

    g.displayGraph();

    return 0;
}