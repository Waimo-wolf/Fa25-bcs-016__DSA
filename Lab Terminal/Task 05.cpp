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

int main() {
    int key[V], parent[V], total = 0;
    bool inMST[V] = {false};
    for (int i = 0; i < V; i++) { key[i] = INF; parent[i] = -1; }
    key[0] = 0;

    cout << "Edges in the Minimum Spanning Tree:" << endl;
    for (int c = 0; c < V; c++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;
        if (key[u] == INF) { cout << "Graph is not connected" << endl; return 1; }
        inMST[u] = true;
        if (parent[u] != -1) {
            cout << names[parent[u]] << " - " << names[u] << "  weight = " << key[u] << endl;
            total += key[u];
        }
        for (int v = 0; v < V; v++)
            if (g[u][v] > 0 && !inMST[v] && g[u][v] < key[v]) {
                key[v] = g[u][v];
                parent[v] = u;
            }
    }
    cout << "Total weight = " << total << endl;
    return 0;
}
