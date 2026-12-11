#include "../include/Graph.h"

int main() {

    Graph g(false);

    for (int i = 1; i <= 6; i++) {
        g.addVertex(i);
    }

    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 10);
    g.addEdge(2, 4, 3);
    g.addEdge(2, 5, 7);
    g.addEdge(3, 6, 2);

    cout << "Original Graph:" << endl;
    g.displayGraph();

    vector<int> bfs = g.BFS(1);

    cout << "\nBFS Traversal: ";

    for (int vertex : bfs) {
        cout << vertex << " ";
    }

    vector<int> dfs = g.DFS(1);

    cout << "\nDFS Traversal: ";

    for (int vertex : dfs) {
        cout << vertex << " ";
    }

    cout << endl;

    return 0;
}