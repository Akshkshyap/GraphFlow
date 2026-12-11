#include "crow.h"
#include "../include/Graph.h"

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

    // Graph endpoint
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

    app.port(8080).run();

    return 0;
}