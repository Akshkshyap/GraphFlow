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

vector<int> Graph::DFS(int start)const{

    vector<int> result;

    if(!hasVertex(start)){
        return result;
    }

    unordered_set<int> visited;

    dfsHelper(start, visited, result);

    return result;
}

void Graph::dijkstraHelper(
    int source,
    unordered_map<int, long long>& dist,
    unordered_map<int, int>& parent) const {

    if(!hasVertex(source)){
        return;
    }

    // Initialize all distances
    for(const auto& node : adj){
        dist[node.first] = LLONG_MAX;
    }

    // Min-heap: {distance, vertex}
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    dist[source] = 0;

    pq.push({0, source});

    while(!pq.empty()){

        long long currDist = pq.top().first;
        int curr = pq.top().second;

        pq.pop();

        // Ignore outdated entries
        if(currDist > dist[curr]) {
            continue;
        }

        for(const auto& neighbour : adj.at(curr)) {

            int next = neighbour.first;
            int weight = neighbour.second;

            if(currDist + weight < dist[next]) {

                dist[next] = currDist + weight;

                parent[next] = curr;

                pq.push({dist[next], next});
            }
        }
    }
}

unordered_map<int, long long> Graph::dijkstra(int source)const{

    unordered_map<int, long long> dist;

    unordered_map<int, int> parent;

    dijkstraHelper(source, dist, parent);

    return dist;
}


pair<long long, vector<int>> Graph::shortestPath(
    int source, int destination) const {

    if (!hasVertex(source) || !hasVertex(destination)) {
        return {-1, {}};
    }

    unordered_map<int, long long> dist;
    unordered_map<int, int> parent;

    dijkstraHelper(source, dist, parent);

    if (dist[destination] == LLONG_MAX) {
        return {-1, {}};
    }

    vector<int> path;

    int curr = destination;

    while (curr != source) {

        path.push_back(curr);

        curr = parent.at(curr);
    }

    path.push_back(source);

    reverse(path.begin(), path.end());

    return {dist[destination], path};
}