
#include <iostream>
#include <vector>
using namespace std;

// Recursive DFS function
void DFS(int vertex, vector<int> graph[], bool visited[])
{
    // Mark current vertex as visited
    visited[vertex] = true;

    // Display current vertex
    cout << vertex << " ";

    // Visit all connected vertices
    for (int i = 0; i < graph[vertex].size(); i++)
    {
        int next = graph[vertex][i];

        // If vertex is not visited, call DFS again
        if (!visited[next])
        {
            DFS(next, graph, visited);
        }
    }
}

int main()
{
    const int V = 5;

    vector<int> graph[V];
    bool visited[V] = {false};

    // Add edges to the graph
    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(0);
    graph[1].push_back(3);
    graph[2].push_back(0);
    graph[2].push_back(4);
    graph[3].push_back(1);
    graph[4].push_back(2);

    cout << "DFS Traversal: ";

    // Start DFS from vertex 0
    DFS(0, graph, visited);

    return 0;
}
