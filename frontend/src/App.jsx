import { useState, useEffect } from "react";

import GraphCanvas from "./components/GraphCanvas";
import ControlPanel from "./components/ControlPanel";
import ResultPanel from "./components/ResultPanel";

import * as api from "./services/api";

import "./App.css";


// Validate integer input
function parseInteger(value) {

    if (String(value).trim() === "") {
        throw new Error("Please enter all required values");
    }

    const number = Number(value);

    if (!Number.isInteger(number) ||
        number < -2147483648 ||
        number > 2147483647) {

        throw new Error("Please enter a valid integer");
    }

    return number;
}


// Generate an undirected edge ID
function edgeId(u, v) {

    return `e-${Math.min(u, v)}-${Math.max(u, v)}`;
}


function App() {

    const [elements, setElements] = useState([]);

    const [vertexCount, setVertexCount] = useState(0);
    const [edgeCount, setEdgeCount] = useState(0);

    const [error, setError] = useState("");
    const [message, setMessage] = useState("");

    const [result, setResult] = useState(null);

    const [highlightedNodes, setHighlightedNodes] = useState([]);
    const [highlightedEdges, setHighlightedEdges] = useState([]);

    const [busy, setBusy] = useState(true);


    // Fetch graph from backend
    async function loadGraph() {

        const graph = await api.getGraph();

        const nodes = graph.vertices.map(vertex => ({

            data: {
                id: String(vertex.id)
            }
        }));

        const edges = graph.edges.map(edge => ({

            data: {
                id: edgeId(edge.source, edge.target),
                source: String(edge.source),
                target: String(edge.target),
                weight: edge.weight
            }
        }));

        setElements([...nodes, ...edges]);

        setVertexCount(graph.vertexCount);
        setEdgeCount(graph.edgeCount);
    }


    // Load initial graph
    useEffect(() => {

        loadGraph()
            .catch(err => setError(err.message))
            .finally(() => setBusy(false));

    }, []);


    // Handle all button operations
    async function handleAction(action, ...args) {

        setBusy(true);

        setError("");
        setMessage("");

        setResult(null);

        setHighlightedNodes([]);
        setHighlightedEdges([]);

        try {

            const values = args.map(parseInteger);

            let response;

            let graphModified = false;

            switch (action) {

                case "addVertex":

                    response = await api.addVertex(values[0]);

                    graphModified = true;

                    break;


                case "removeVertex":

                    response = await api.removeVertex(values[0]);

                    graphModified = true;

                    break;


                case "addEdge":

                    response = await api.addEdge(
                        values[0],
                        values[1],
                        values[2]
                    );

                    graphModified = true;

                    break;


                case "removeEdge":

                    response = await api.removeEdge(
                        values[0],
                        values[1]
                    );

                    graphModified = true;

                    break;


                case "updateWeight":

                    response = await api.updateWeight(
                        values[0],
                        values[1],
                        values[2]
                    );

                    graphModified = true;

                    break;


                case "bfs":

                    response = await api.runBFS(values[0]);

                    setResult({
                        title: "BFS Traversal",
                        text: response.traversal.join(" → ")
                    });

                    setHighlightedNodes(response.traversal);

                    break;


                case "dfs":

                    response = await api.runDFS(values[0]);

                    setResult({
                        title: "DFS Traversal",
                        text: response.traversal.join(" → ")
                    });

                    setHighlightedNodes(response.traversal);

                    break;


                case "dijkstra": {

                    response = await api.runDijkstra(
                        values[0],
                        values[1]
                    );

                    if (response.distance === -1) {

                        setResult({
                            title: "Dijkstra",
                            text: "No path exists"
                        });

                        break;
                    }

                    setResult({
                        title: "Dijkstra Shortest Path",

                        text:
                            `Path: ${response.path.join(" → ")}\n` +
                            `Distance: ${response.distance}`
                    });

                    setHighlightedNodes(response.path);

                    const pathEdges = [];

                    for (let i = 0; i < response.path.length - 1; i++) {

                        const u = response.path[i];
                        const v = response.path[i + 1];

                        pathEdges.push(edgeId(u, v));
                    }

                    setHighlightedEdges(pathEdges);

                    break;
                }


                case "cycle":

                    response = await api.detectCycle();

                    setResult({
                        title: "Cycle Detection",

                        text: response.hasCycle
                            ? "Cycle exists in the graph"
                            : "No cycle exists in the graph"
                    });

                    break;


                case "components": {

                    response = await api.getComponents();

                    const componentText = response.components
                        .map((component, index) =>
                            `Component ${index + 1}: ${component.join(", ")}`
                        )
                        .join("\n");

                    setResult({

                        title: "Connected Components",

                        text:
                            `Total: ${response.components.length}\n\n` +
                            componentText +
                            `\n\nConnected: ${response.connected ? "Yes" : "No"}` +
                            `\nIsolated vertices: ${response.isolated.join(", ") || "None"}`
                    });

                    break;
                }


                default:

                    throw new Error("Unknown operation");
            }


            // Refresh visualization after graph modification
            if (graphModified) {

                setMessage(response.message);

                await loadGraph();
            }
            else {

                setMessage("Algorithm executed successfully");
            }

        }
        catch (err) {

            setError(err.message);
        }
        finally {

            setBusy(false);
        }
    }


    return (

        <div className="app">

            <header className="header">

                <h1>GraphFlow</h1>

                <p>Dynamic Graph & Network Simulator</p>

            </header>


            {error && (

                <p className="error-message">
                    {error}
                </p>
            )}


            <div className="dashboard">

                <ControlPanel
                    onAction={handleAction}
                    busy={busy}
                />


                <main className="graph-panel">

                    <h2>Graph Visualization</h2>

                    <GraphCanvas
                        elements={elements}
                        highlightedNodes={highlightedNodes}
                        highlightedEdges={highlightedEdges}
                    />

                    <div className="graph-legend">

                        <span>🔵 Normal Vertex</span>

                        <span>🟢 Highlighted Vertex</span>

                    </div>

                </main>


                <ResultPanel
                    vertexCount={vertexCount}
                    edgeCount={edgeCount}
                    result={result}
                    message={message}
                />

            </div>

        </div>
    );
}

export default App;