#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define V 6  // Number of vertices

// Find vertex with minimum distance
int minDistance(vector<int>& dist, vector<bool>& visited) {
    int min = INT_MAX, min_index;
    
    for (int v = 0; v < V; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Print shortest path distances
void printSolution(vector<int>& dist, int src) {
    cout << "Vertex\t\tDistance from Source (" << src << ")\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t\t" << dist[i] << endl;
    }
}

// Dijkstra's algorithm
void dijkstra(int graph[V][V], int src) {
    vector<int> dist(V, INT_MAX);  // Distance from source
    vector<bool> visited(V, false);  // Visited vertices
    
    dist[src] = 0;  // Distance to source is 0
    
    for (int count = 0; count < V - 1; count++) {
        // Pick minimum distance vertex
        int u = minDistance(dist, visited);
        visited[u] = true;
        
        // Update distances of adjacent vertices
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && 
                dist[u] != INT_MAX && 
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
    
    printSolution(dist, src);
}

int main() {
    // Example graph (0 means no edge)
    int graph[V][V] = {
        {0, 4, 0, 0, 0, 0},
        {4, 0, 8, 0, 0, 0},
        {0, 8, 0, 7, 0, 4},
        {0, 0, 7, 0, 9, 14},
        {0, 0, 0, 9, 0, 10},
        {0, 0, 4, 14, 10, 0}
    };
    
    cout << "Single Source Shortest Path (Dijkstra's Algorithm):\n\n";
    dijkstra(graph, 0);
    
    return 0;
}

/*
Sample Output:
Single Source Shortest Path (Dijkstra's Algorithm):

Vertex		Distance from Source (0)
0		0
1		4
2		12
3		19
4		28
5		16
*/
