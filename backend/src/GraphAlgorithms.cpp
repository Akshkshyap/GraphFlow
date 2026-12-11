#include "../include/Graph.h"

vector<int> Graph::BFS(int start) const {

    vector<int> result;

    if (!hasVertex(start)) {
        return result;
    }

    unordered_set<int> visited;

    queue<int> q;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {

        int curr = q.front();
        q.pop();

        result.push_back(curr);

        for (const auto& neighbour : adj.at(curr)) {

            int next = neighbour.first;

            if (!visited.count(next)) {

                q.push(next);
                visited.insert(next);
            }
        }
    }

    return result;
}

void Graph::dfsHelper(int vertex, unordered_set<int>& visited, vector<int>& result) const {

    visited.insert(vertex);

    result.push_back(vertex);

    for (const auto& neighbour : adj.at(vertex)) {

        int next = neighbour.first;

        if (!visited.count(next)) {

            dfsHelper(next, visited, result);
        }
    }
}

vector<int> Graph::DFS(int start) const {

    vector<int> result;

    if (!hasVertex(start)) {
        return result;
    }

    unordered_set<int> visited;

    dfsHelper(start, visited, result);

    return result;
}