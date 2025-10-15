#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define V 5  // Number of vertices

// Find vertex with minimum key value
int minKey(vector<int>& key, vector<bool>& mstSet) {
    int min = INT_MAX, min_index;
    
    for (int v = 0; v < V; v++) {
        if (!mstSet[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

// Print MST
void printMST(vector<int>& parent, int graph[V][V]) {
    cout << "Edge \tWeight\n";
    int totalWeight = 0;
    for (int i = 1; i < V; i++) {
        cout << parent[i] << " - " << i << " \t" << graph[i][parent[i]] << endl;
        totalWeight += graph[i][parent[i]];
    }
    cout << "Total weight of MST: " << totalWeight << endl;
}

// Prim's algorithm for MST
void primMST(int graph[V][V]) {
    vector<int> parent(V);     // Store MST
    vector<int> key(V, INT_MAX);  // Key values
    vector<bool> mstSet(V, false);  // Vertices in MST
    
    key[0] = 0;      // Start from first vertex
    parent[0] = -1;  // First node is root
    
    for (int count = 0; count < V - 1; count++) {
        // Pick minimum key vertex
        int u = minKey(key, mstSet);
        mstSet[u] = true;
        
        // Update key values of adjacent vertices
        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }
    
    printMST(parent, graph);
}

int main() {
    // Example graph represented as adjacency matrix
    int graph[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };
    
    cout << "Minimum Spanning Tree using Prim's Algorithm:\n";
    primMST(graph);
    
    return 0;
}

/*
Sample Output:
Minimum Spanning Tree using Prim's Algorithm:
Edge 	Weight
0 - 1 	2
1 - 2 	3
0 - 3 	6
1 - 4 	5
Total weight of MST: 16
*/
