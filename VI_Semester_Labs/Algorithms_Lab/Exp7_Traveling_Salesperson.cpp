#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

#define N 4  // Number of cities

int minCost = INT_MAX;
vector<int> bestPath;

// Calculate lower bound for current path
int calculateBound(int graph[N][N], vector<bool>& visited, int currentCost, int level) {
    int bound = currentCost;
    
    // Add minimum edge cost for remaining cities
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            int minEdge = INT_MAX;
            for (int j = 0; j < N; j++) {
                if (i != j && graph[i][j] < minEdge)
                    minEdge = graph[i][j];
            }
            if (minEdge != INT_MAX)
                bound += minEdge;
        }
    }
    
    return bound;
}

// TSP using backtracking
void tspBacktrack(int graph[N][N], vector<bool>& visited, vector<int>& path, 
                  int currentCost, int level, int currentCity) {
    // If all cities visited, return to starting city
    if (level == N) {
        int totalCost = currentCost + graph[currentCity][0];
        if (totalCost < minCost) {
            minCost = totalCost;
            bestPath = path;
            bestPath.push_back(0);  // Return to start
        }
        return;
    }
    
    // Try all unvisited cities
    for (int i = 0; i < N; i++) {
        if (!visited[i] && graph[currentCity][i] != 0) {
            visited[i] = true;
            path.push_back(i);
            
            tspBacktrack(graph, visited, path, 
                        currentCost + graph[currentCity][i], 
                        level + 1, i);
            
            // Backtrack
            visited[i] = false;
            path.pop_back();
        }
    }
}

int main() {
    // Distance matrix (0 means no direct path)
    int graph[N][N] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    
    vector<bool> visited(N, false);
    vector<int> path;
    
    visited[0] = true;  // Start from city 0
    path.push_back(0);
    
    cout << "Traveling Salesperson Problem\n";
    cout << "Distance Matrix:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << graph[i][j] << "\t";
        cout << endl;
    }
    
    tspBacktrack(graph, visited, path, 0, 1, 0);
    
    cout << "\nMinimum Cost: " << minCost << endl;
    cout << "Best Path: ";
    for (int city : bestPath)
        cout << city << " -> ";
    cout << "END" << endl;
    
    return 0;
}

/*
Sample Output:
Traveling Salesperson Problem
Distance Matrix:
0	10	15	20	
10	0	35	25	
15	35	0	30	
20	25	30	0	

Minimum Cost: 80
Best Path: 0 -> 1 -> 3 -> 2 -> 0 -> END
*/
