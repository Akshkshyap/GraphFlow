export async function getGraph() {

    const response = await fetch("/api/graph");

    if (!response.ok) {

        throw new Error("Failed to fetch graph");
    }

    const data = await response.json();

    return data;
}