#include "../include/Graph.h"

Graph::Graph(bool directed) {
    this->directed = directed;
}

bool Graph::addVertex(int vertex) {

    if (adj.count(vertex)) {
        return false;
    }

    adj[vertex] = {};

    return true;
}

bool Graph::addEdge(int u, int v, int weight) {

    if (!adj.count(u) || !adj.count(v)) {
        return false;
    }

    if (adj[u].count(v)) {
        return false;
    }

    adj[u][v] = weight;

    if (!directed) {
        adj[v][u] = weight;
    }

    return true;
}

void Graph::displayGraph() const {

    for (const auto& vertex : adj) {

        cout << vertex.first << " -> ";

        for (const auto& neighbour : vertex.second) {

            cout << "(" << neighbour.first
                 << ", " << neighbour.second
                 << ") ";
        }

        cout << endl;
    }
}