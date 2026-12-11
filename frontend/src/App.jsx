import { useState, useEffect } from "react";
import GraphCanvas from "./components/GraphCanvas";
import { getGraph } from "./services/api";
import "./App.css";

function App() {

    const [elements, setElements] = useState([]);
    const [vertexCount, setVertexCount] = useState(0);
    const [edgeCount, setEdgeCount] = useState(0);
    const [error, setError] = useState("");

    // Fetch graph data from C++ backend
    async function loadGraph() {

        try {

            setError("");

            const graph = await getGraph();

            // Convert vertices into Cytoscape format
            const nodes = graph.vertices.map(vertex => ({

                data: {
                    id: String(vertex.id)
                }
            }));

            // Convert edges into Cytoscape format
            const edges = graph.edges.map(edge => ({

                data: {
                    id: `e-${edge.source}-${edge.target}`,
                    source: String(edge.source),
                    target: String(edge.target),
                    weight: edge.weight
                }
            }));

            // Combine vertices and edges
            setElements([...nodes, ...edges]);

            // Update graph statistics
            setVertexCount(graph.vertexCount);
            setEdgeCount(graph.edgeCount);

        }
        catch (err) {

            setError(err.message);
        }
    }

    // Load graph when the application starts
    useEffect(() => {

        loadGraph();

    }, []);

    return (

        <div className="app">

            {/* Header */}

            <header className="header">

                <h1>GraphFlow</h1>

                <p>Dynamic Graph & Network Simulator</p>

            </header>


            {/* Error Message */}

            {error && (

                <p className="error-message">

                    {error}

                </p>
            )}


            <div className="dashboard">

                {/* Left Panel */}

                <aside className="control-panel">

                    <h2>Graph Controls</h2>

                    <button disabled>Add Vertex</button>

                    <button disabled>Remove Vertex</button>

                    <button disabled>Add Edge</button>

                    <button disabled>Remove Edge</button>

                    <button disabled>Update Weight</button>


                    <h2>Algorithms</h2>

                    <button disabled>BFS</button>

                    <button disabled>DFS</button>

                    <button disabled>Dijkstra</button>

                    <button disabled>Detect Cycle</button>

                    <button disabled>
                        Connected Components
                    </button>

                </aside>


                {/* Centre Panel */}

                <main className="graph-panel">

                    <h2>Graph Visualization</h2>

                    <GraphCanvas elements={elements} />

                </main>


                {/* Right Panel */}

                <aside className="result-panel">

                    <h2>Graph Statistics</h2>

                    <div className="stat-card">

                        <p>Total Vertices</p>

                        <h1>{vertexCount}</h1>

                    </div>

                    <div className="stat-card">

                        <p>Total Edges</p>

                        <h1>{edgeCount}</h1>

                    </div>


                    <h2>Algorithm Results</h2>

                    <p>No algorithm executed yet.</p>

                </aside>

            </div>

        </div>
    );
}

export default App;