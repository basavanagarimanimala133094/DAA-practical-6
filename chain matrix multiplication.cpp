#include <iostream>
#include <vector>
#include <climits>

using namespace std;

// Function to find the minimum number of scalar multiplications
int matrixChainOrder(const vector<int>& p) {
    int n = p.size() - 1; // Number of matrices
    
    // dp[i][j] stores the minimum multiplication cost for matrices Ai...Aj
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    // l is the chain length.
    for (int l = 2; l <= n; l++) {
        for (int i = 1; i <= n - l + 1; i++) {
            int j = i + l - 1;
            dp[i][j] = INT_MAX;

            // Try all possible places to split the product
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j] + p[i - 1] * p[k] * p[j];
                
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                }
            }
        }
    }

    // The result for multiplying matrices A1...An is at dp[1][n]
    return dp[1][n];
}

int main() {
    // Array representing matrix dimensions
    // e.g., A1 is 10x20, A2 is 20x30, A3 is 30x40, A4 is 40x30
    vector<int> dimensions = {10, 20, 30, 40, 30};
    
    int minOps = matrixChainOrder(dimensions);
    
    cout << "Minimum number of scalar multiplications is: " << minOps << endl;
    
    return 0;
}
