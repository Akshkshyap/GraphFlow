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

bool Graph::undirectedCycleHelper(
    int vertex,
    int parent,
    unordered_set<int>& visited) const {

    visited.insert(vertex);

    for (const auto& neighbour : adj.at(vertex)) {

        int next = neighbour.first;

        // Detect self-loop
        if (next == vertex) {
            return true;
        }

        if (!visited.count(next)) {

            if (undirectedCycleHelper(next, vertex, visited)) {
                return true;
            }
        }
        else if (next != parent) {

            return true;
        }
    }

    return false;
}

bool Graph::directedCycleHelper(
    int vertex,
    unordered_map<int, int>& state) const {

    state[vertex] = 1;

    for (const auto& neighbour : adj.at(vertex)) {

        int next = neighbour.first;

        if (state[next] == 1) {
            return true;
        }

        if (state[next] == 0) {

            if (directedCycleHelper(next, state)) {
                return true;
            }
        }
    }

    state[vertex] = 2;

    return false;
}

bool Graph::hasCycle() const {

    if (directed) {

        unordered_map<int, int> state;

        for (const auto& node : adj) {

            int vertex = node.first;

            if (state[vertex] == 0) {

                if (directedCycleHelper(vertex, state)) {
                    return true;
                }
            }
        }
    }
    else {

        unordered_set<int> visited;

        for (const auto& node : adj) {

            int vertex = node.first;

            if (!visited.count(vertex)) {

                if (undirectedCycleHelper(
                        vertex, vertex, visited)) {

                    return true;
                }
            }
        }
    }

    return false;
}

vector<vector<int>> Graph::connectedComponents() const {

    if (directed) {
        throw logic_error(
            "Connected components require an undirected graph");
    }

    vector<vector<int>> components;

    unordered_set<int> visited;

    for (const auto& node : adj) {

        int vertex = node.first;

        if (!visited.count(vertex)) {

            vector<int> component;

            dfsHelper(vertex, visited, component);

            components.push_back(component);
        }
    }

    return components;
}

bool Graph::isConnected() const {

    if (directed) {
        throw logic_error("Connectivity check requires an undirected graph");
    }

    if (adj.empty()) {
        return true;
    }

    int start = adj.begin()->first;

    vector<int> result = BFS(start);

    return result.size() == adj.size();
}


vector<int> Graph::getIsolatedVertices() const {

    unordered_set<int> connected;

    for (const auto& node : adj) {

        int vertex = node.first;

        for (const auto& neighbour : node.second) {

            connected.insert(vertex);

            connected.insert(neighbour.first);
        }
    }

    vector<int> isolated;

    for (const auto& node : adj) {
        if (!connected.count(node.first)) {
            isolated.push_back(node.first);
        }
    }

    return isolated;
}

bool Graph::isReachable(
    int source, int destination) const {

    if (!hasVertex(source) || !hasVertex(destination)) {
        return false;
    }

    vector<int> result = BFS(source);

    for (int vertex : result) {

        if (vertex == destination) {
            return true;
        }
    }

    return false;
}