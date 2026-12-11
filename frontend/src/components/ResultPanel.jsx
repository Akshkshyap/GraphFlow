function ResultPanel({
    vertexCount,
    edgeCount,
    result,
    message
}) {

    return (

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


            <h2>Operation Status</h2>

            <div className="result-card">

                {message || "Ready"}

            </div>


            <h2>Algorithm Results</h2>

            <div className="result-card">

                {result ? (

                    <>

                        <h3>{result.title}</h3>

                        <pre>{result.text}</pre>

                    </>

                ) : (

                    <p>No algorithm executed yet.</p>

                )}

            </div>

        </aside>
    );
}

export default ResultPanel;