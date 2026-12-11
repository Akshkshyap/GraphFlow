#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <unordered_set>
#include <climits>
#include <algorithm>
#include <functional>
#include <utility>

using namespace std;

class Graph {
private:
    unordered_map<int, unordered_map<int, int>> adj;

    bool directed;

    void dfsHelper(int vertex, unordered_set<int>& visited, vector<int>& result) const;

    void dijkstraHelper(int source, unordered_map<int, long long>& dist, unordered_map<int, int>& parent) const;
public:
    Graph(bool directed = false);

    bool addVertex(int vertex);
    bool addEdge(int u, int v, int weight = 1);

    bool removeVertex(int vertex);
    bool removeEdge(int u, int v);
    bool updateEdgeWeight(int u, int v, int weight);

    bool hasVertex(int vertex) const;
    bool hasEdge(int u, int v) const;

    int getVertexCount() const;
    int getEdgeCount() const;

    vector<int> BFS(int start) const;
    vector<int> DFS(int start) const;

    unordered_map<int, long long> dijkstra(int source) const;

    pair<long long, vector<int>> shortestPath(int source, int destination) const;

    void displayGraph() const;
};

#endif