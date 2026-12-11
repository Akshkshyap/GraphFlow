#include "../include/Graph.h"

Graph::Graph(bool directed) {
    this->directed = directed;
}

bool Graph::addVertex(int vertex) {

    if(adj.count(vertex)) {
        return false;
    }

    adj[vertex] = {};

    return true;
}

bool Graph::addEdge(int u, int v, int weight) {
    if(weight < 0) {
        return false;
    }
    
    if(!hasVertex(u) || !hasVertex(v)) {
        return false;
    }

    if(hasEdge(u, v)) {
        return false;
    }

    adj[u][v] = weight;

    if(!directed) {
        adj[v][u] = weight;
    }

    return true;
}

bool Graph::hasVertex(int vertex) const {
    return adj.count(vertex) > 0;
}

bool Graph::hasEdge(int u, int v) const {

    if(!hasVertex(u) || !hasVertex(v)) {
        return false;
    }

    return adj.at(u).count(v) > 0;
}

bool Graph::removeVertex(int vertex) {

    if(!hasVertex(vertex)) {
        return false;
    }

    for(auto& node : adj) {
        node.second.erase(vertex);
    }

    adj.erase(vertex);

    return true;
}

bool Graph::removeEdge(int u, int v) {

    if(!hasEdge(u, v)) {
        return false;
    }

    adj[u].erase(v);

    if(!directed) {
        adj[v].erase(u);
    }

    return true;
}

bool Graph::updateEdgeWeight(int u, int v, int weight) {
    if(weight < 0) {
        return false;
    }

    if(!hasEdge(u, v)) {
        return false;
    }

    adj[u][v] = weight;

    if(!directed) {
        adj[v][u] = weight;
    }

    return true;
}

int Graph::getVertexCount() const {
    return adj.size();
}

int Graph::getEdgeCount() const {

    int count = 0;
    int selfLoops = 0;

    for(const auto& node : adj) {

        count += node.second.size();

        if(node.second.count(node.first)) {
            selfLoops++;
        }
    }

    if(!directed) {
        count = (count + selfLoops) / 2;
    }

    return count;
}

void Graph::displayGraph() const {

    for(const auto& vertex : adj) {

        cout << vertex.first << " -> ";

        for(const auto& neighbour : vertex.second) {

            cout << "(" << neighbour.first
                 << ", " << neighbour.second
                 << ") ";
        }

        cout << endl;
    }
}

vector<int> Graph::getVertices() const {

    vector<int> vertices;

    for (const auto& node : adj) {

        vertices.push_back(node.first);
    }

    return vertices;
}

vector<tuple<int, int, int>> Graph::getEdges() const {

    vector<tuple<int, int, int>> edges;

    for (const auto& node : adj) {

        int u = node.first;

        for (const auto& neighbour : node.second) {

            int v = neighbour.first;
            int weight = neighbour.second;

            if (directed || u <= v) {

                edges.push_back({u, v, weight});
            }
        }
    }

    return edges;
}

bool Graph::isDirected() const {

    return directed;
}