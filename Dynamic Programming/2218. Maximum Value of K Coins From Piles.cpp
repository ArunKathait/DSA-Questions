**********************************************APPROACH 1st(MEMOIZATION)****************************************************

class Solution {// Time Complexity:  O(n * k²)            Space Complexity: O(n * k)
public:
    // dp[index][k] stores the maximum value we can obtain
    // starting from the current pile (index) with k coins remaining.
    int dp[1001][2001];

    int solve(int index, int n, vector<vector<int>>& piles, int k)
    {
        // Base case:
        // All piles have been processed OR no coins are left to pick.
        if(index >= n || k == 0)
        {
            return 0;
        }

        // If this state has already been calculated,
        // return the previously stored answer.
        if(dp[index][k] != -1)
        {
            return dp[index][k];
        }

        // Option 1: Skip the current pile.
        // Move to the next pile without picking any coins.
        int skip = solve(index + 1, n, piles, k);

        int take = 0;

        // Stores the sum of coins picked from the current pile.
        int sum = 0;

        // Option 2: Take coins from the current pile.
        // We can take at most k coins or the total coins available
        // in the current pile, whichever is smaller.
        for(int j = 0; j < min((int)piles[index].size(), k); j++)
        {
            // Pick the next coin from the top of the current pile.
            sum += piles[index][j];

            // Calculate the maximum value:
            // Current pile's coin sum +
            // Maximum value from remaining piles with remaining coins.
            //
            // j + 1 coins have been picked from the current pile.
            take = max(take, sum + solve(index + 1, n, piles, k - (j + 1)));
        }

        // Store and return the maximum of:
        // 1. Taking coins from the current pile.
        // 2. Skipping the current pile.
        return dp[index][k] = max(take, skip);
    }

    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        int n = piles.size();

        // Initialize the DP array with -1.
        // -1 indicates that a state has not been calculated yet.
        memset(dp, -1, sizeof(dp));

        // Start from the first pile with k coins available.
        return solve(0, n, piles, k);
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Maximum Value of K Coins From Piles              │
├──────────────────────────────────────────────────┤
│ Approach: Recursion + Memoization (Top-Down DP)  │
│                                                  │
│ Key Idea:                                        │
│ For every pile, we have two choices:             │
│ 1. Skip the current pile.                        │
│ 2. Take 1 to k coins from the top.               │
│                                                  │
│ Maintain a running sum of picked coins and       │
│ maximize the value across both choices.          │
│                                                  │
│ DP State: dp[index][k]                           │
│ - index = Current pile                           │
│ - k = Remaining coins to pick                    │
│                                                  │
│ Time Complexity:  O(n * k²)                      │
│ Space Complexity: O(n * k)                       │
│                                                  │
│ Extra Space: O(n * k) for DP array               │
│ Recursion Stack: O(n)                            │
│                                                  │
│ Optimization: Memoization avoids recalculating   │
│ overlapping subproblems.                         │
└──────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(TABULATION)**************************************************


class Solution {// Time Complexity:  O(n * k²)                            Space Complexity: O(n * k) 
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        int n = piles.size();

        // dp[i][coins] represents the maximum value we can obtain
        // by selecting at most 'coins' coins from the first 'i' piles.
        //
        // Initially, all values are 0 because picking no coins
        // gives a value of 0.
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));

        // Process each pile one by one.
        for(int i = 1; i <= n; i++)
        {
            // Try different coin limits from 0 to k.
            for(int coins = 0; coins <= k; coins++)
            {
                // Stores the sum of coins picked from the current pile.
                int sum = 0;

                // Try taking 0, 1, 2... coins from the current pile.
                // We cannot take more than:
                // 1. Coins available in the current pile.
                // 2. Remaining coin limit.
                for(int currentCoins = 0;
                    currentCoins <= min((int)piles[i - 1].size(), coins);
                    currentCoins++)
                {
                    // If we take at least one coin,
                    // add the next coin from the top of the current pile.
                    if(currentCoins > 0)
                    {
                        sum += piles[i - 1][currentCoins - 1];
                    }

                    // Calculate the total value:
                    // 1. sum = Value of coins picked from the current pile.
                    // 2. dp[i-1][coins-currentCoins] =
                    //    Maximum value obtained from previous piles
                    //    using the remaining coin allowance.
                    //
                    // Choose the maximum value among all possibilities.
                    dp[i][coins] = max(
                        dp[i][coins],
                        sum + dp[i - 1][coins - currentCoins]
                    );
                }
            }
        }

        // Maximum value obtained using at most k coins
        // from all n piles.
        return dp[n][k];
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Maximum Value of K Coins From Piles              │
├──────────────────────────────────────────────────┤
│ Approach: Bottom-Up DP (Tabulation)              │
│                                                  │
│ Key Idea:                                        │
│ For each pile, try taking 0 to k coins from      │
│ the top. Maintain a running prefix sum and       │
│ combine it with the best value from previous     │
│ piles using the remaining coin allowance.        │
│                                                  │
│ DP State: dp[i][coins]                           │
│ - i = Number of piles considered                 │
│ - coins = Maximum coins allowed                  │
│                                                  │
│ Transition:                                      │
│ dp[i][coins] = max(sum + dp[i-1][coins-current]) │
│                                                  │
│ Time Complexity:  O(n * k²)                      │
│ Space Complexity: O(n * k)                       │
│                                                  │
│ Extra Space: O(n * k)                            │
│ Recursion Stack: O(1)                            │
└──────────────────────────────────────────────────┘

*/
