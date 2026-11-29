************************************************APPROACH 1st(MEMOIZATION)*************************************************

class Solution {// Time Complexity:  O(n² + n × B)                   Space Complexity: O(n × B) 
public:
    // DP state:
    // dp[n][budget] represents the maximum number of items
    // we can obtain using the first n items with the given budget.
    int dp[1001][1501];

    int solve(int n, int budget, int minPrice,
              vector<vector<int>>& items, vector<int>& copies)
    {
        // Base case:
        // If no items are left, we can spend the remaining budget
        // on items having the minimum price.
        if(n == 0)
        {
            return budget / minPrice;
        }

        // If this state has already been calculated, return its result.
        if(dp[n][budget] != -1)
        {
            return dp[n][budget];
        }

        // Option 1: TAKE the current item.
        int take = 0;

        // Current item's price.
        int price = items[n - 1][1];

        // We can take the current item only if we have enough budget.
        if(price <= budget)
        {
            // 1: Count the current item.
            // copies[n - 1]: Count additional copies associated with it.
            // Reduce the budget by the current item's price.
            // Move to the previous item.
            take = 1 + copies[n - 1] +
                   solve(n - 1, budget - price, minPrice, items, copies);
        }

        // Option 2: SKIP the current item.
        // Move to the previous item without reducing the budget.
        int skip = solve(n - 1, budget, minPrice, items, copies);

        // Store and return the maximum result of both choices.
        return dp[n][budget] = max(take, skip);
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Stores the number of additional copies for each item.
        vector<int> copies(n);

        // Find the minimum price among all items.
        int minPrice = INT_MAX;

        // Precompute the number of additional copies for every item.
        for(int i = 0; i < n; i++)
        {
            minPrice = min(minPrice, items[i][1]);

            int copy = 0;

            for(int j = 0; j < n; j++)
            {
                // Do not compare an item with itself.
                if(i == j)
                {
                    continue;
                }

                // If the ID of another item is divisible by
                // the current item's ID, count it as an additional copy.
                else if(items[j][0] % items[i][0] == 0)
                {
                    copy++;
                }
            }

            // Store the total additional copies for this item.
            copies[i] = copy;
        }

        // Initialize the DP array with -1 (uncomputed states).
        memset(dp, -1, sizeof(dp));

        // Start recursion with all items and the full budget.
        return solve(n, budget, minPrice, items, copies);
    }
};

/*

┌────────────────────────────────────────────────┐
│ Maximum Sale Items                             │
├────────────────────────────────────────────────┤
│ Approach: Precomputation + Recursion + Memo.   │
│                                                │
│ Key Idea:                                      │
│ Precompute additional copies for each item     │
│ and use DP to maximize items within budget.    │
│                                                │
│ 1. Find the minimum item price.                │
│ 2. Count divisible item IDs for each item.     │
│ 3. Take: Count item + copies + remaining DP.   │
│ 4. Skip: Move to previous item, same budget.   │
│ 5. Store max(take, skip) in DP.                │
│                                                │
│ DP State: dp[n][budget]                        │
│                                                │
│ Time Complexity:  O(n² + n × B)                │
│ Space Complexity: O(n × B)                     │
│ Extra Space:      O(n × B)                     │
└────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)**************************************************

class Solution {// Time Complexity:  O(n² + n × B)                        Space Complexity: O(n × B)
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Stores the number of additional copies for each item.
        vector<int> copies(n);

        // Stores the minimum price among all items.
        int minPrice = INT_MAX;

        // STEP 1: Precompute minimum price and additional copies.
        for(int i = 0; i < n; i++)
        {
            // Update the minimum item price.
            minPrice = min(minPrice, items[i][1]);

            int copy = 0;

            // Check every other item to count additional copies.
            for(int j = 0; j < n; j++)
            {
                // Skip comparing an item with itself.
                if(i == j)
                    continue;

                // If another item's ID is divisible by the current
                // item's ID, count it as an additional copy.
                if(items[j][0] % items[i][0] == 0)
                {
                    copy++;
                }
            }

            // Store the additional copies for the current item.
            copies[i] = copy;
        }

        // STEP 2: Create the DP table.
        // dp[i][b] represents the maximum number of items
        // using the first i items with a budget of b.
        vector<vector<int>> dp(n + 1, vector<int>(budget + 1, 0));

        // STEP 3: Initialize the base case.
        // When no items are left, we can spend the remaining
        // budget on items having the minimum price.
        for(int b = 0; b <= budget; b++)
        {
            dp[0][b] = b / minPrice;
        }

        // STEP 4: Fill the DP table using bottom-up approach.
        for(int i = 1; i <= n; i++)
        {
            for(int b = 0; b <= budget; b++)
            {
                // OPTION 1: SKIP the current item.
                // Move to the previous item without reducing the budget.
                int skip = dp[i - 1][b];

                // OPTION 2: TAKE the current item.
                int take = 0;

                // Price of the current item.
                int price = items[i - 1][1];

                // We can take the item only if its price
                // is less than or equal to the available budget.
                if(price <= b)
                {
                    // Count:
                    // 1                  -> Current item
                    // copies[i - 1]      -> Additional copies
                    // dp[i-1][b-price]   -> Best result using previous
                    //                      items with remaining budget.
                    take = 1 + copies[i - 1] +
                           dp[i - 1][b - price];
                }

                // Choose whichever option gives more items.
                dp[i][b] = max(take, skip);
            }
        }

        // STEP 5: Return the maximum number of items
        // using all n items and the complete budget.
        return dp[n][budget];
    }
};

/*

┌────────────────────────────────────────────────┐
│ Maximum Sale Items                             │
├────────────────────────────────────────────────┤
│ Approach: Bottom-Up DP (0/1 Knapsack)          │
│                                                │
│ Key Idea:                                      │
│ Precompute additional copies for each item     │
│ and maximize the number of items within budget │
│ using take/skip decisions.                     │
│                                                │
│ 1. Find minimum item price.                    │
│ 2. Precompute divisible IDs (copies).          │
│ 3. Initialize dp[0][b] = b / minPrice.         │
│ 4. Skip: dp[i-1][b].                           │
│ 5. Take: 1 + copies[i-1]                       │
│          + dp[i-1][b-price].                   │
│ 6. Store max(take, skip).                      │
│                                                │
│ DP State: dp[i][b]                             │
│                                                │
│ Time Complexity:  O(n² + n × B)                │
│ Space Complexity: O(n × B)                     │
│ Extra Space:      O(n × B)                     │
└────────────────────────────────────────────────┘

*/
