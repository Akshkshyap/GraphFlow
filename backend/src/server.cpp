#include "crow.h"
#include "../include/Graph.h"

// Convert a vector into a JSON array
crow::json::wvalue::list toJson(const vector<int>& values) {

    crow::json::wvalue::list result;

    for (int value : values) {
        result.emplace_back(value);
    }

    return result;
}

// Generate response for graph modifications
crow::response sendResponse(bool success, string message) {

    crow::json::wvalue result;

    result["success"] = success;
    result["message"] = message;

    return crow::response(success ? 200 : 400, result);
}

// Read and validate an integer from JSON
bool readInt(const crow::json::rvalue& body,
             const string& key, int& value) {

    if (!body || body.t() != crow::json::type::Object ||
        !body.has(key)) {
        return false;
    }

    if (body[key].t() != crow::json::type::Number) {
        return false;
    }

    double number = body[key].d();

    if (!(number >= INT_MIN && number <= INT_MAX)) {
        return false;
    }

    value = static_cast<int>(number);

    return number == value;
}

int main() {

    crow::SimpleApp app;

    Graph g(false);

    // Initial graph
    for (int i = 1; i <= 4; i++) {
        g.addVertex(i);
    }

    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 10);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 2);


    // Home endpoint
    CROW_ROUTE(app, "/")([]() {

        return "GraphFlow Backend is running!";
    });


    // Get complete graph
    CROW_ROUTE(app, "/api/graph")([&g]() {

        crow::json::wvalue result;

        crow::json::wvalue::list vertices;
        crow::json::wvalue::list edges;

        for (int vertex : g.getVertices()) {

            crow::json::wvalue node;

            node["id"] = vertex;

            vertices.push_back(std::move(node));
        }

        for (const auto& edge : g.getEdges()) {

            auto [u, v, weight] = edge;

            crow::json::wvalue e;

            e["source"] = u;
            e["target"] = v;
            e["weight"] = weight;

            edges.push_back(std::move(e));
        }

        result["vertices"] = std::move(vertices);
        result["edges"] = std::move(edges);

        result["directed"] = g.isDirected();

        result["vertexCount"] = g.getVertexCount();
        result["edgeCount"] = g.getEdgeCount();

        return result;
    });


    // Add vertex
    CROW_ROUTE(app, "/api/vertex")
    .methods(crow::HTTPMethod::POST)
    ([&g](const crow::request& req) {

        auto body = crow::json::load(req.body);

        int vertex;

        if (!readInt(body, "vertex", vertex)) {
            return sendResponse(false, "Invalid vertex ID");
        }

        bool success = g.addVertex(vertex);

        return sendResponse(
            success,
            success ? "Vertex added successfully"
                    : "Vertex already exists"
        );
    });


    // Remove vertex
    CROW_ROUTE(app, "/api/vertex/<int>")
    .methods(crow::HTTPMethod::DELETE)
    ([&g](int vertex) {

        bool success = g.removeVertex(vertex);

        return sendResponse(
            success,
            success ? "Vertex removed successfully"
                    : "Vertex does not exist"
        );
    });


    // Add edge
    CROW_ROUTE(app, "/api/edge")
    .methods(crow::HTTPMethod::POST)
    ([&g](const crow::request& req) {

        auto body = crow::json::load(req.body);

        int u, v, weight;

        if (!readInt(body, "source", u) ||
            !readInt(body, "target", v) ||
            !readInt(body, "weight", weight)) {

            return sendResponse(false, "Invalid edge data");
        }

        bool success = g.addEdge(u, v, weight);

        return sendResponse(
            success,
            success ? "Edge added successfully"
                    : "Invalid vertices, weight or duplicate edge"
        );
    });


    // Remove edge
    CROW_ROUTE(app, "/api/edge")
    .methods(crow::HTTPMethod::DELETE)
    ([&g](const crow::request& req) {

        auto body = crow::json::load(req.body);

        int u, v;

        if (!readInt(body, "source", u) ||
            !readInt(body, "target", v)) {

            return sendResponse(false, "Invalid edge data");
        }

        bool success = g.removeEdge(u, v);

        return sendResponse(
            success,
            success ? "Edge removed successfully"
                    : "Edge does not exist"
        );
    });


    // Update edge weight
    CROW_ROUTE(app, "/api/edge")
    .methods(crow::HTTPMethod::PUT)
    ([&g](const crow::request& req) {

        auto body = crow::json::load(req.body);

        int u, v, weight;

        if (!readInt(body, "source", u) ||
            !readInt(body, "target", v) ||
            !readInt(body, "weight", weight)) {

            return sendResponse(false, "Invalid edge data");
        }

        bool success = g.updateEdgeWeight(u, v, weight);

        return sendResponse(
            success,
            success ? "Weight updated successfully"
                    : "Invalid edge or weight"
        );
    });


    // BFS
    CROW_ROUTE(app, "/api/bfs/<int>")
    ([&g](int source) {

        if (!g.hasVertex(source)) {
            return sendResponse(false, "Source does not exist");
        }

        crow::json::wvalue result;

        result["traversal"] = toJson(g.BFS(source));

        return crow::response(result);
    });


    // DFS
    CROW_ROUTE(app, "/api/dfs/<int>")
    ([&g](int source) {

        if (!g.hasVertex(source)) {
            return sendResponse(false, "Source does not exist");
        }

        crow::json::wvalue result;

        result["traversal"] = toJson(g.DFS(source));

        return crow::response(result);
    });


    // Dijkstra shortest path
    CROW_ROUTE(app, "/api/shortest-path/<int>/<int>")
    ([&g](int source, int destination) {

        if (!g.hasVertex(source) ||
            !g.hasVertex(destination)) {

            return sendResponse(false, "Invalid vertices");
        }

        auto pathResult = g.shortestPath(source, destination);

        crow::json::wvalue result;

        result["distance"] = pathResult.first;
        result["path"] = toJson(pathResult.second);

        return crow::response(result);
    });


    // Cycle detection
    CROW_ROUTE(app, "/api/cycle")([&g]() {

        crow::json::wvalue result;

        result["hasCycle"] = g.hasCycle();

        return result;
    });


    // Connected components
    CROW_ROUTE(app, "/api/components")([&g]() {

        crow::json::wvalue result;

        crow::json::wvalue::list components;

        for (const auto& component : g.connectedComponents()) {

            components.emplace_back(toJson(component));
        }

        result["components"] = std::move(components);
        result["connected"] = g.isConnected();

        result["isolated"] = toJson(g.getIsolatedVertices());

        return result;
    });


    app.bindaddr("127.0.0.1").port(8080).run();

    return 0;
}