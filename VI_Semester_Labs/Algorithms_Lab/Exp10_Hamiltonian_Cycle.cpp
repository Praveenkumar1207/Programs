#include <iostream>
#include <vector>
using namespace std;

#define V 5

// Print the Hamiltonian cycle
void printSolution(vector<int>& path) {
    cout << "Hamiltonian Cycle found:" << endl;
    for (int i = 0; i < V; i++)
        cout << path[i] << " -> ";
    cout << path[0] << endl;
}

// Check if vertex v can be added at index pos
bool isSafe(int v, bool graph[V][V], vector<int>& path, int pos) {
    // Check if vertex is adjacent to previous vertex
    if (!graph[path[pos - 1]][v])
        return false;
    
    // Check if vertex already included in path
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return false;
    
    return true;
}

// Recursive function to find Hamiltonian cycle
bool hamCycleUtil(bool graph[V][V], vector<int>& path, int pos) {
    // Base case: all vertices included
    if (pos == V) {
        // Check if there's edge from last to first vertex
        if (graph[path[pos - 1]][path[0]])
            return true;
        return false;
    }
    
    // Try different vertices as next candidate
    for (int v = 1; v < V; v++) {
        if (isSafe(v, graph, path, pos)) {
            path[pos] = v;
            
            // Recur to construct rest of path
            if (hamCycleUtil(graph, path, pos + 1))
                return true;
            
            path[pos] = -1;  // Backtrack
        }
    }
    
    return false;
}

// Main function to find Hamiltonian cycle
bool hamCycle(bool graph[V][V]) {
    vector<int> path(V, -1);
    path[0] = 0;  // Start from vertex 0
    
    if (!hamCycleUtil(graph, path, 1)) {
        cout << "No Hamiltonian Cycle exists" << endl;
        return false;
    }
    
    printSolution(path);
    return true;
}

int main() {
    // Example graph
    bool graph[V][V] = {
        {0, 1, 0, 1, 0},
        {1, 0, 1, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };
    
    cout << "Hamiltonian Cycle Problem\n\n";
    hamCycle(graph);
    
    return 0;
}

/*
Sample Output:
Hamiltonian Cycle Problem

Hamiltonian Cycle found:
0 -> 1 -> 2 -> 4 -> 3 -> 0
*/
