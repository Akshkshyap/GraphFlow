import { useEffect, useRef } from "react";
import cytoscape from "cytoscape";

function GraphCanvas({
    elements,
    highlightedNodes,
    highlightedEdges
}) {

    const containerRef = useRef(null);
    const cyRef = useRef(null);

    // Create and update the graph
    useEffect(() => {

        const cy = cytoscape({

            container: containerRef.current,

            elements: elements,

            style: [

                {
                    selector: "node",

                    style: {
                        "background-color": "#3b82f6",
                        "label": "data(id)",
                        "color": "#ffffff",
                        "text-valign": "center",
                        "text-halign": "center",
                        "width": 45,
                        "height": 45,
                        "font-size": 16
                    }
                },

                {
                    selector: "edge",

                    style: {
                        "width": 3,
                        "line-color": "#64748b",
                        "curve-style": "bezier",
                        "label": "data(weight)",
                        "color": "#ffffff",
                        "font-size": 14,
                        "text-background-color": "#0f172a",
                        "text-background-opacity": 1,
                        "text-background-padding": 4
                    }
                },

                {
                    selector: "node.highlighted",

                    style: {
                        "background-color": "#22c55e",
                        "border-width": 3,
                        "border-color": "#86efac"
                    }
                },

                {
                    selector: "edge.highlighted",

                    style: {
                        "line-color": "#22c55e",
                        "width": 6
                    }
                }
            ],

            layout: {
                name: "circle",
                padding: 70
            }
        });

        cyRef.current = cy;

        return () => {
            cy.destroy();
            cyRef.current = null;
        };

    }, [elements]);


    // Highlight algorithm results
    useEffect(() => {

        const cy = cyRef.current;

        if (!cy) {
            return;
        }

        cy.elements().removeClass("highlighted");

        for (const id of highlightedNodes) {

            cy.getElementById(String(id))
              .addClass("highlighted");
        }

        for (const id of highlightedEdges) {

            cy.getElementById(id)
              .addClass("highlighted");
        }

    }, [elements, highlightedNodes, highlightedEdges]);


    return (

        <div
            ref={containerRef}
            className="graph-canvas"
        />
    );
}

export default GraphCanvas;