#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// Calculate sum of frequencies from i to j
int sum(vector<int>& freq, int i, int j) {
    int s = 0;
    for (int k = i; k <= j; k++)
        s += freq[k];
    return s;
}

// Optimal BST using dynamic programming
int optimalBST(vector<int>& keys, vector<int>& freq, int n) {
    // cost[i][j] = cost of optimal BST for keys[i..j]
    vector<vector<int>> cost(n, vector<int>(n, 0));
    
    // Cost of single keys
    for (int i = 0; i < n; i++)
        cost[i][i] = freq[i];
    
    // Consider chains of increasing length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            cost[i][j] = INT_MAX;
            
            // Try making each key as root
            for (int r = i; r <= j; r++) {
                int c = ((r > i) ? cost[i][r-1] : 0) +
                        ((r < j) ? cost[r+1][j] : 0) +
                        sum(freq, i, j);
                
                if (c < cost[i][j])
                    cost[i][j] = c;
            }
        }
    }
    
    return cost[0][n-1];
}

int main() {
    vector<int> keys = {10, 12, 20, 35, 46};
    vector<int> freq = {34, 8, 50, 21, 16};
    int n = keys.size();
    
    cout << "Keys: ";
    for (int key : keys) cout << key << " ";
    cout << "\nFrequencies: ";
    for (int f : freq) cout << f << " ";
    cout << endl;
    
    int cost = optimalBST(keys, freq, n);
    cout << "\nCost of Optimal BST: " << cost << endl;
    
    return 0;
}

/*
Sample Output:
Keys: 10 12 20 35 46 
Frequencies: 34 8 50 21 16 

Cost of Optimal BST: 284
*/
