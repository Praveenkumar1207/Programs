#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 0/1 Knapsack using Dynamic Programming
int knapsack(int W, vector<int>& wt, vector<int>& val, int n) {
    // dp[i][w] = maximum value with first i items and capacity w
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    
    // Build table in bottom-up manner
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (wt[i - 1] <= w) {
                // Include or exclude current item
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], 
                              dp[i - 1][w]);
            } else {
                // Can't include current item
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    
    // Print selected items
    cout << "\nItems selected: ";
    int res = dp[n][W];
    int w = W;
    for (int i = n; i > 0 && res > 0; i--) {
        if (res != dp[i - 1][w]) {
            cout << i - 1 << " ";
            res -= val[i - 1];
            w -= wt[i - 1];
        }
    }
    cout << endl;
    
    return dp[n][W];
}

int main() {
    vector<int> val = {60, 100, 120, 80};
    vector<int> wt = {10, 20, 30, 25};
    int W = 50;  // Knapsack capacity
    int n = val.size();
    
    cout << "0/1 Knapsack Problem\n";
    cout << "Knapsack Capacity: " << W << endl;
    cout << "\nItem\tWeight\tValue" << endl;
    for (int i = 0; i < n; i++) {
        cout << i << "\t" << wt[i] << "\t" << val[i] << endl;
    }
    
    int maxValue = knapsack(W, wt, val, n);
    cout << "\nMaximum value: " << maxValue << endl;
    
    return 0;
}

/*
Sample Output:
0/1 Knapsack Problem
Knapsack Capacity: 50

Item	Weight	Value
0	10	60
1	20	100
2	30	120
3	25	80

Items selected: 2 1 

Maximum value: 220
*/
