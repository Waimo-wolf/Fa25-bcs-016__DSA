#include <iostream>
#include <string>
using namespace std;

const int V = 5, INF = 1000000;

// Pharmacy delivery network: weights are distances in km
string names[V] = {"Warehouse", "Main Pharmacy", "City Branch", "Hospital Branch", "Town Branch"};
int g[V][V] = {
    {0, 4, 7, 0, 0},
    {4, 0, 2, 5, 0},
    {7, 2, 0, 3, 8},
    {0, 5, 3, 0, 4},
    {0, 0, 8, 4, 0}
};

void printPath(int parent[], int v) {
    if (parent[v] != -1) { printPath(parent, parent[v]); cout << " -> "; }
    cout << names[v];
}

int main() {
    int src;
    for (int i = 0; i < V; i++) cout << i << " = " << names[i] << endl;
    cout << "Enter source vertex: ";
    if (!(cin >> src) || src < 0 || src >= V) { cout << "Invalid source" << endl; return 1; }

    int dist[V], parent[V];
    bool done[V] = {false};
    for (int i = 0; i < V; i++) { dist[i] = INF; parent[i] = -1; }
    dist[src] = 0;

    for (int c = 0; c < V; c++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = true;
        for (int v = 0; v < V; v++)
            if (g[u][v] > 0 && !done[v] && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
    }

    cout << "\nShortest distances from " << names[src] << ":" << endl;
    for (int i = 0; i < V; i++)
        if (dist[i] < INF) {
            cout << names[i] << " = " << dist[i] << "  Path: ";
            printPath(parent, i);
            cout << endl;
        }
    return 0;
}
