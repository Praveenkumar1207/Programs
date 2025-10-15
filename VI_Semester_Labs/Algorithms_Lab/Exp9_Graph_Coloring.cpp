#include <iostream>
#include <vector>
using namespace std;

#define V 5  // Number of vertices

// Check if color assignment is safe
bool isSafe(int v, bool graph[V][V], vector<int>& color, int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] && c == color[i])
            return false;
    return true;
}

// Recursive function to solve graph coloring
bool graphColoringUtil(bool graph[V][V], int m, vector<int>& color, int v) {
    // Base case: all vertices assigned a color
    if (v == V)
        return true;
    
    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c;  // Assign color
            
            // Recur to assign colors to rest of vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return true;
            
            color[v] = 0;  // Backtrack
        }
    }
    
    return false;  // No solution with m colors
}

// Main function to solve graph coloring
bool graphColoring(bool graph[V][V], int m) {
    vector<int> color(V, 0);
    
    if (!graphColoringUtil(graph, m, color, 0)) {
        cout << "Solution does not exist with " << m << " colors" << endl;
        return false;
    }
    
    // Print solution
    cout << "Solution exists with " << m << " colors:" << endl;
    for (int i = 0; i < V; i++)
        cout << "Vertex " << i << " ---> Color " << color[i] << endl;
    
    return true;
}

int main() {
    // Example graph (adjacency matrix)
    bool graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 0},
        {1, 1, 0, 1, 1},
        {1, 0, 1, 0, 1},
        {0, 0, 1, 1, 0}
    };
    
    int m = 3;  // Number of colors
    
    cout << "Graph Coloring Problem\n";
    cout << "Number of vertices: " << V << endl;
    cout << "Number of colors: " << m << endl << endl;
    
    graphColoring(graph, m);
    
    return 0;
}

/*
Sample Output:
Graph Coloring Problem
Number of vertices: 5
Number of colors: 3

Solution exists with 3 colors:
Vertex 0 ---> Color 1
Vertex 1 ---> Color 2
Vertex 2 ---> Color 3
Vertex 3 ---> Color 2
Vertex 4 ---> Color 1
*/
