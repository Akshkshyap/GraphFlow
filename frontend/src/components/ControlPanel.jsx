import { useState } from "react";

function ControlPanel({ onAction, busy }) {

    const [vertex, setVertex] = useState("");
    const [source, setSource] = useState("");
    const [target, setTarget] = useState("");
    const [weight, setWeight] = useState("1");

    return (

        <aside className="control-panel">

            <h2>Graph Controls</h2>

            <label>Vertex ID</label>

            <input
                type="number"
                placeholder="Enter vertex ID"
                value={vertex}
                onChange={e => setVertex(e.target.value)}
            />

            <button
                disabled={busy}
                onClick={() => onAction("addVertex", vertex)}
            >
                Add Vertex
            </button>

            <button
                disabled={busy}
                onClick={() => onAction("removeVertex", vertex)}
            >
                Remove Vertex
            </button>


            <h2>Edge Controls</h2>

            <label>Source Vertex</label>

            <input
                type="number"
                placeholder="Source"
                value={source}
                onChange={e => setSource(e.target.value)}
            />

            <label>Destination Vertex</label>

            <input
                type="number"
                placeholder="Destination"
                value={target}
                onChange={e => setTarget(e.target.value)}
            />

            <label>Edge Weight</label>

            <input
                type="number"
                min="0"
                placeholder="Weight"
                value={weight}
                onChange={e => setWeight(e.target.value)}
            />

            <button
                disabled={busy}
                onClick={() =>
                    onAction("addEdge", source, target, weight)
                }
            >
                Add Edge
            </button>

            <button
                disabled={busy}
                onClick={() =>
                    onAction("removeEdge", source, target)
                }
            >
                Remove Edge
            </button>

            <button
                disabled={busy}
                onClick={() =>
                    onAction("updateWeight", source, target, weight)
                }
            >
                Update Weight
            </button>


            <h2>Algorithms</h2>

            <button
                disabled={busy}
                onClick={() => onAction("bfs", source)}
            >
                BFS
            </button>

            <button
                disabled={busy}
                onClick={() => onAction("dfs", source)}
            >
                DFS
            </button>

            <button
                disabled={busy}
                onClick={() =>
                    onAction("dijkstra", source, target)
                }
            >
                Dijkstra
            </button>

            <button
                disabled={busy}
                onClick={() => onAction("cycle")}
            >
                Detect Cycle
            </button>

            <button
                disabled={busy}
                onClick={() => onAction("components")}
            >
                Connected Components
            </button>

        </aside>
    );
}

export default ControlPanel;