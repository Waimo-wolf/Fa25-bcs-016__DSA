
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// BFS function
void BFS(int start, vector<int> graph[], bool visited[])
{
    queue<int> q;

    // Mark starting vertex as visited
    visited[start] = true;

    // Insert starting vertex into queue
    q.push(start);

    while (!q.empty())
    {
        // Get front vertex
        int vertex = q.front();
        q.pop();

        cout << vertex << " ";

        // Visit all connected vertices
        for (int i = 0; i < graph[vertex].size(); i++)
        {
            int next = graph[vertex][i];

            if (!visited[next])
            {
                visited[next] = true;
                q.push(next);
            }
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

    cout << "BFS Traversal: ";

    // Start BFS from vertex 0
    BFS(0, graph, visited);

    return 0;
}
