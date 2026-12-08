
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph
{
private:
    int vertices;
    vector<int> *adj;

public:

    // Constructor
    Graph(int v)
    {
        vertices = v;
        adj = new vector<int>[vertices];
    }

    // Add an edge
    void addEdge(int source, int destination)
    {
        if (source < 0 || source >= vertices ||
            destination < 0 || destination >= vertices)
        {
            cout << "Invalid vertex!\n";
            return;
        }

        // Add edge in both directions
        adj[source].push_back(destination);
        adj[destination].push_back(source);
    }

    // Display graph
    void displayGraph()
    {
        cout << "\nGraph:\n";

        for (int i = 0; i < vertices; i++)
        {
            cout << i << " -> ";

            for (int j = 0; j < adj[i].size(); j++)
            {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    // Recursive DFS
    void DFSHelper(int vertex, bool visited[])
    {
        visited[vertex] = true;

        cout << vertex << " ";

        for (int i = 0; i < adj[vertex].size(); i++)
        {
            int next = adj[vertex][i];

            if (!visited[next])
            {
                DFSHelper(next, visited);
            }
        }
    }

    void DFS(int start)
    {
        if (start < 0 || start >= vertices)
        {
            cout << "Invalid starting vertex!\n";
            return;
        }

        bool *visited = new bool[vertices];

        for (int i = 0; i < vertices; i++)
        {
            visited[i] = false;
        }

        cout << "\nDFS Traversal: ";

        DFSHelper(start, visited);

        delete[] visited;
    }

    // BFS
    void BFS(int start)
    {
        if (start < 0 || start >= vertices)
        {
            cout << "Invalid starting vertex!\n";
            return;
        }

        bool *visited = new bool[vertices];

        for (int i = 0; i < vertices; i++)
        {
            visited[i] = false;
        }

        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty())
        {
            int vertex = q.front();
            q.pop();

            cout << vertex << " ";

            for (int i = 0; i < adj[vertex].size(); i++)
            {
                int next = adj[vertex][i];

                if (!visited[next])
                {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }

        delete[] visited;
    }

    // Destructor
    ~Graph()
    {
        delete[] adj;
    }
};

int main()
{
    Graph g(5);

    // Add graph edges
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    int choice;
    int start;

    do
    {
        cout << "\n\n===== GRAPH MENU =====\n";
        cout << "1. Display Graph\n";
        cout << "2. DFS Traversal\n";
        cout << "3. BFS Traversal\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                g.displayGraph();
                break;

            case 2:
                cout << "Enter starting vertex: ";
                cin >> start;
                g.DFS(start);
                break;

            case 3:
                cout << "Enter starting vertex: ";
                cin >> start;
                g.BFS(start);
                break;

            case 4:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
