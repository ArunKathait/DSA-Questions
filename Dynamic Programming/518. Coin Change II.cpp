*************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// TIME:  O(n × amount)           SPACE: O(n × amount) + recursion stack
public:
    int solve(int index, int n, vector<int>& coins, int amount, vector<vector<int>>& dp)
    {
        // Base case 1:
        // If amount becomes 0, we have successfully formed the target.
        // There is exactly one way to do this: select no more coins.
        if(amount == 0)
        {
            return 1;
        }

        // Base case 2:
        // If we have exhausted all coins or the remaining amount
        // becomes negative, this combination is invalid.
        if(index >= n || amount < 0)
        {
            return 0;
        }

        // Check whether we have already calculated this state.
        // If yes, return the previously stored result.
        if(dp[index][amount] != -1)
        {
            return dp[index][amount];
        }

        // TAKE:
        // Select the current coin.
        // Subtract its value from the remaining amount.
        // Keep the same index because we can use the same coin
        // multiple times (unlimited supply).
        int take = solve(index, n, coins, amount - coins[index], dp);

        // NOT TAKE:
        // Skip the current coin completely.
        // Move to the next index to consider another coin.
        int notTake = solve(index + 1, n, coins, amount, dp);

        // Add both results because we need the total number
        // of valid combinations.
        // Store the answer in DP to avoid recalculating states.
        return dp[index][amount] = take + notTake;
    }

    int change(int amount, vector<int>& coins) {

        int n = coins.size();

        // DP dimensions:
        // Rows    = number of coins (index)
        // Columns = remaining amount (0 to amount)
        //
        // -1 means this state has not been calculated yet.
        vector<vector<int>> dp(n, vector<int>(amount + 1, -1));

        // Start with the first coin and the complete target amount.
        return solve(0, n, coins, amount, dp);
    }
};

/*

┌────────────────────────────────────────────────┐
│           LEETCODE 518 – COIN CHANGE II        │
├────────────────────────────────────────────────┤
│ Pattern: Unbounded Knapsack + Counting DP      │
│                                                │
│ PROBLEM:                                       │
│ Count the number of combinations to make       │
│ the target amount using given coins.           │
│ Each coin can be used unlimited times.          │
│                                                │
│ DP STATE:                                      │
│ dp[index][amount]                              │
│ Number of ways to form remaining amount        │
│ using coins from current index onwards.        │
│                                                │
│ BASE CASES:                                    │
│ amount == 0  → return 1                        │
│ (Target formed successfully – one way)         │
│                                                │
│ index >= n   → return 0                        │
│ (No coins left to form the amount)             │
│                                                │
│ amount < 0   → return 0                        │
│ (Remaining amount becomes invalid)             │
│                                                │
│ CHOICES:                                       │
│                                                │
│ 1. TAKE:                                       │
│ solve(index, amount - coins[index])            │
│ • Select current coin.                         │
│ • Reduce remaining amount.                     │
│ • Same index because coin can be reused.       │
│                                                │
│ 2. NOT TAKE:                                   │
│ solve(index + 1, amount)                       │
│ • Skip current coin completely.                │
│ • Move to the next coin.                       │
│                                                │
│ DP TRANSITION:                                 │
│ dp[index][amount] = take + notTake             │
│                                                │
│ WHY ADD?                                       │
│ Count valid combinations from both choices.    │
│                                                │
│ MEMOIZATION:                                   │
│ If dp[index][amount] != -1, return stored      │
│ answer instead of recalculating the state.     │
│                                                │
│ INITIAL CALL:                                  │
│ solve(0, n, coins, amount, dp)                 │
│                                                │
│ COMPLEXITY:                                    │
│ Time:  O(n × amount)                           │
│ Space: O(n × amount) + O(n + amount) stack     │
└────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)*************************************************

class Solution {// TIME:  O(n × amount)           SPACE: O(n × amount)
public:
    int change(int amount, vector<int>& coins) {

        int n = coins.size();

        // dp[i][target] = number of ways to make 'target'
        // using coins from index i to n-1 (unlimited supply).
        //
        // Using unsigned long long avoids intermediate overflow
        // on LeetCode's test cases (the final answer fits in int).
        vector<vector<unsigned long long>> dp(n + 1, vector<unsigned long long>(amount + 1, 0));

        // Base case: target 0 can always be formed in exactly 1 way
        // (choose no coins), for every index.
        for(int i = 0; i <= n; i++)
        {
            dp[i][0] = 1;
        }

        // Row n (no coins left) with target > 0 stays 0 (invalid).

        // Fill from the last coin to the first,
        // mirroring the recursion: index goes from n-1 down to 0.
        for(int index = n - 1; index >= 0; index--)
        {
            for(int target = 1; target <= amount; target++)
            {
                // NOT TAKE: skip the current coin, move to next index.
                unsigned long long notTake = dp[index + 1][target];

                // TAKE: use current coin, stay on the same index
                // (unlimited supply). Only valid if target - coin >= 0.
                unsigned long long take = 0;
                if(target - coins[index] >= 0)
                {
                    take = dp[index][target - coins[index]];
                }

                dp[index][target] = take + notTake;
            }
        }

        // Answer corresponds to solve(0, amount).
        return (int)dp[0][amount];
    }
};

/*

┌────────────────────────────────────────────────────┐
│           LEETCODE 518 – COIN CHANGE II            │
├────────────────────────────────────────────────────┤
│ PATTERN: Unbounded Knapsack – Counting DP          │
│                                                    │
│ DP STATE:                                          │
│ dp[index][target]                                  │
│ Number of combinations to form target using coins  │
│ from current index onwards.                        │
│                                                    │
│ DP SIZE:                                           │
│ (n + 1) × (amount + 1)                             │
│                                                    │
│ DATA TYPE:                                         │
│ unsigned long long                                 │
│ Stores larger intermediate combination counts.     │
│                                                    │
│ BASE CASE:                                         │
│ dp[i][0] = 1                                       │
│ One way to make amount 0: choose nothing.          │
│ dp[n][target] = 0 for target > 0                   │
│ No coins left → Cannot form positive amount.       │
│                                                    │
│ LOOP ORDER:                                        │
│ index  = n-1 → 0                                   │
│ target = 1 → amount                                │
│                                                    │
│ TAKE:                                              │
│ dp[index][target - coins[index]]                   │
│ Same index → Current coin can be reused.           │
│ Condition: target >= coins[index]                  │
│                                                    │
│ NOT TAKE:                                          │
│ dp[index + 1][target]                              │
│ Next index → Skip current coin.                    │
│                                                    │
│ TRANSITION:                                        │
│ dp[index][target] = take + notTake                 │
│                                                    │
│ FINAL ANSWER:                                      │
│ dp[0][amount]                                      │
│                                                    │
│ TIME:  O(n × amount)                               │
│ SPACE: O(n × amount)                               │
├────────────────────────────────────────────────────┤
│ KEY IDEAS:                                         │
│ • Same index for TAKE → Unlimited coin reuse.      │
│ • Next index for NOT TAKE → Skip current coin.     │
│ • Add both choices → Count combinations.           │
│ • Each combination is counted only once.           │
│ • Cast final result to int as required by function.│
└────────────────────────────────────────────────────┘

*/
