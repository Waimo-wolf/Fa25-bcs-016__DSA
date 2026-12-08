
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store an edge
struct Edge
{
    int source;
    int destination;
    int weight;
};

// Compare edges according to weight
bool compareEdges(Edge a, Edge b)
{
    return a.weight < b.weight;
}

// Find the parent of a vertex
int findParent(int parent[], int vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }

    return findParent(parent, parent[vertex]);
}

// Join two sets
void unionSets(int parent[], int a, int b)
{
    int parentA = findParent(parent, a);
    int parentB = findParent(parent, b);

    parent[parentA] = parentB;
}

int main()
{
    int vertices, edgesCount;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter number of edges: ";
    cin >> edgesCount;

    if (vertices <= 0 || edgesCount < 0)
    {
        cout << "Invalid graph size!\n";
        return 0;
    }

    vector<Edge> edges;

    // Take edges from the user
    for (int i = 0; i < edgesCount; i++)
    {
        Edge e;

        cout << "\nEnter source, destination and weight: ";
        cin >> e.source >> e.destination >> e.weight;

        if (e.source < 0 || e.source >= vertices ||
            e.destination < 0 || e.destination >= vertices ||
            e.source == e.destination)
        {
            cout << "Invalid edge! Enter this edge again.\n";
            i--;
            continue;
        }

        edges.push_back(e);
    }

    // Sort edges from smallest weight to largest
    sort(edges.begin(), edges.end(), compareEdges);

    // Initially, every vertex is its own parent
    int *parent = new int[vertices];

    for (int i = 0; i < vertices; i++)
    {
        parent[i] = i;
    }

    int totalWeight = 0;
    int selectedEdges = 0;

    cout << "\n===== MINIMUM SPANNING TREE =====\n";

    // Select edges for MST
    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i].source;
        int v = edges[i].destination;
        int w = edges[i].weight;

        int parentU = findParent(parent, u);
        int parentV = findParent(parent, v);

        // Select edge only if it does not create a cycle
        if (parentU != parentV)
        {
            cout << u << " -- " << v
                 << "  Weight: " << w << endl;

            unionSets(parent, u, v);

            totalWeight += w;
            selectedEdges++;
        }

        // MST is complete
        if (selectedEdges == vertices - 1)
        {
            break;
        }
    }

    // Check whether all vertices are connected
    if (selectedEdges == vertices - 1)
    {
        cout << "\nMinimum Total Weight: " << totalWeight << endl;
    }
    else
    {
        cout << "\nMST is not possible!";
        cout << "\nThe graph is disconnected.\n";
    }

    delete[] parent;

    return 0;
}
