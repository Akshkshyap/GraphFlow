import { useEffect, useRef } from "react";
import cytoscape from "cytoscape";

function GraphCanvas({ elements }) {

    const containerRef = useRef(null);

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
                }
            ],

            layout: {
                name: "circle",
                padding: 80
            }
        });

        return () => {
            cy.destroy();
        };

    }, [elements]);

    return (
        <div
            ref={containerRef}
            className="graph-canvas"
        />
    );
}

export default GraphCanvas;