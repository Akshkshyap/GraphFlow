#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <unordered_map>

using namespace std;

class Graph {
private:
    unordered_map<int, unordered_map<int, int>> adj;

    bool directed;

public:
    Graph(bool directed = false);

    bool addVertex(int vertex);

    bool addEdge(int u, int v, int weight = 1);

    void displayGraph() const;
};

#endif