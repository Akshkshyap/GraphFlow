#include "../include/Graph.h"

void printPath(pair<long long, vector<int>> result) {

    if (result.first == -1) {
        cout << "No path exists." << endl;
        return;
    }

    cout << "Shortest distance: "
         << result.first << endl;

    cout << "Shortest path: ";

    for (size_t i = 0; i < result.second.size(); i++) {

        cout << result.second[i];

        if (i + 1 < result.second.size()) {
            cout << " -> ";
        }
    }

    cout << endl;
}

int main() {

    Graph g(false);

    for (int i = 1; i <= 4; i++) {
        g.addVertex(i);
    }

    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 10);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 2);

    cout << "Original Graph:" << endl;

    g.displayGraph();

    cout << "\nShortest distances from vertex 1:" << endl;

    auto distances = g.dijkstra(1);

    for (const auto& node : distances) {

        cout << node.first << " -> ";

        if (node.second == LLONG_MAX) {
            cout << "INF";
        }
        else {
            cout << node.second;
        }

        cout << endl;
    }

    cout << "\nShortest path from 1 to 4:" << endl;

    printPath(g.shortestPath(1, 4));

    return 0;
}