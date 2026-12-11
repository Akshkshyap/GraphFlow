async function request(url, method = "GET", body = null) {

    const options = {
        method: method,
        headers: {
            "Content-Type": "application/json"
        }
    };

    if (body !== null) {
        options.body = JSON.stringify(body);
    }

    const response = await fetch(url, options);

    const data = await response.json();

    if (!response.ok) {
        throw new Error(data.message || "Request failed");
    }

    return data;
}


// Get graph
export function getGraph() {

    return request("/api/graph");
}


// Add vertex
export function addVertex(vertex) {

    return request("/api/vertex", "POST", {
        vertex
    });
}


// Remove vertex
export function removeVertex(vertex) {

    return request(`/api/vertex/${vertex}`, "DELETE");
}


// Add edge
export function addEdge(source, target, weight) {

    return request("/api/edge", "POST", {
        source,
        target,
        weight
    });
}


// Remove edge
export function removeEdge(source, target) {

    return request("/api/edge", "DELETE", {
        source,
        target
    });
}


// Update weight
export function updateWeight(source, target, weight) {

    return request("/api/edge", "PUT", {
        source,
        target,
        weight
    });
}


// BFS
export function runBFS(source) {

    return request(`/api/bfs/${source}`);
}


// DFS
export function runDFS(source) {

    return request(`/api/dfs/${source}`);
}


// Dijkstra
export function runDijkstra(source, target) {

    return request(`/api/shortest-path/${source}/${target}`);
}


// Cycle detection
export function detectCycle() {

    return request("/api/cycle");
}


// Connected components
export function getComponents() {

    return request("/api/components");
}