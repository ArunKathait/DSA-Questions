**************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// Time:  O(n × 2 × k) = O(nk)     Space: O(n × 2 × k) = O(nk) + O(n) recursion stack
public:

    int solve(int index, int n, int k, vector<int>& prices, int buy, vector<vector<vector<int>>>& dp)
    {
        // BASE CASE:
        // If all days are finished, no more transactions are possible.
        // If k == 0, we have already used all allowed transactions.
        if(index >= n || k == 0)
        {
            return 0;
        }

        // If this state is already calculated, return its stored answer.
        // dp[index][buy][k] represents:
        // Maximum profit from 'index' onwards,
        // with current buy/sell state and k transactions remaining.
        if(dp[index][buy][k] != -1)
        {
            return dp[index][buy][k];
        }

        int profit = 0;

        // CASE 1: We are allowed to BUY a stock.
        if(buy)
        {
            // TAKE:
            // Buy the stock today, so subtract its price.
            // After buying, we must SELL, therefore buy = 0.
            // Transaction count k remains unchanged because
            // buying alone does not complete a transaction.
            int take = -prices[index] + solve(index + 1, n, k, prices, 0, dp);

            // NOT TAKE:
            // Skip buying today and move to the next day.
            // We can still buy, so buy = 1.
            // Transaction count remains unchanged.
            int notTake = solve(index + 1, n, k, prices, 1, dp);

            // Choose whichever option gives maximum profit.
            profit = max(take, notTake);
        }

        // CASE 2: We already bought a stock.
        // Now we have the option to SELL or SKIP.
        else
        {
            // SELL:
            // Sell the stock today and add its price to profit.
            // After selling, we can BUY again, so buy = 1.
            // One complete transaction is finished,
            // therefore decrease k by 1.
            int sell = prices[index] + solve(index + 1, n, k - 1, prices, 1, dp);

            // NOT SELL:
            // Skip selling today and move to the next day.
            // We are still holding the stock, so buy = 0.
            // No transaction is completed, so k remains unchanged.
            int notSell = solve(index + 1, n, k, prices, 0, dp);

            // Choose whichever option gives maximum profit.
            profit = max(sell, notSell);
        }

        // Store the calculated answer to avoid recomputing this state.
        return dp[index][buy][k] = profit;
    }

    int maxProfit(int k, vector<int>& prices)
    {
        int n = prices.size();

        // DP dimensions:
        // n + 1 : Current day (0 to n).
        // 2     : Buy state (0 or 1).
        // k + 1 : Remaining transactions (0 to k).
        //
        // Initially -1 means the state has not been calculated.
        vector<vector<vector<int>>> dp( n + 1, vector<vector<int>>(2, vector<int>(k + 1, -1)));

        // Start from day 0.
        // Initially we are allowed to BUY (buy = 1).
        // We have k transactions available.
        return solve(0, n, k, prices, 1, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│          LEETCODE 188 – BEST TIME TO BUY AND SELL STOCK IV   │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: Recursion + Memoization (3D DP)                    │
├──────────────────────────────────────────────────────────────┤
│ DP STATE: dp[index][buy][k]                                  │
│                                                              │
│ index → Current day we are processing.                       │
│ buy   → 1: Allowed to buy a stock.                           │
│         0: Already holding a stock; can sell it.             │
│ k     → Number of transactions still available.              │
├──────────────────────────────────────────────────────────────┤
│ 1. WHEN buy == 1 (BUY STATE)                                 │
│                                                              │
│    We have two choices:                                      │
│                                                              │
│    TAKE (BUY):                                               │
│    - Buy stock at today's price.                             │
│    - Subtract prices[index] from profit.                     │
│    - Move to buy = 0 because now we hold a stock.            │
│    - k remains SAME because buying doesn't complete          │
│      a transaction.                                          │
│                                                              │
│    take = -prices[index] + solve(index+1, 0, k)              │
│                                                              │
│    NOT TAKE (SKIP):                                          │
│    - Don't buy today.                                        │
│    - Move to the next day.                                   │
│    - Remain in buy = 1 state.                                │
│                                                              │
│    notTake = solve(index+1, 1, k)                            │
│                                                              │
│    profit = max(take, notTake)                               │
├──────────────────────────────────────────────────────────────┤
│ 2. WHEN buy == 0 (SELL STATE)                                │
│                                                              │
│    We have two choices:                                      │
│                                                              │
│    SELL:                                                     │
│    - Sell the stock at today's price.                        │
│    - Add prices[index] to profit.                            │
│    - Move to buy = 1 because we can buy again.               │
│    - Decrease k by 1 because one complete transaction        │
│      (BUY + SELL) is finished.                               │
│                                                              │
│    sell = prices[index] + solve(index+1, 1, k-1)             │
│                                                              │
│    NOT SELL (SKIP):                                          │
│    - Don't sell today.                                       │
│    - Continue holding the stock.                             │
│    - Remain in buy = 0 state.                                │
│    - k remains SAME.                                         │
│                                                              │
│    notSell = solve(index+1, 0, k)                            │
│                                                              │
│    profit = max(sell, notSell)                               │
├──────────────────────────────────────────────────────────────┤
│ 3. BASE CASES                                                │
│                                                              │
│    index >= n → No days remaining → Return 0                 │
│    k == 0       → No transactions remaining → Return 0       │
│                                                              │
│ 4. INITIALIZATION                                            │
│                                                              │
│    dp[n+1][2][k+1] = -1                                      │
│    solve(0, n, k, prices, 1, dp)                             │
│                                                              │
│    Start from day 0, allowed to BUY, with k transactions.    │
├──────────────────────────────────────────────────────────────┤
│ 5. IMPORTANT OBSERVATION                                     │
│                                                              │
│    BUY  → k remains SAME                                     │
│    SELL → k decreases by 1                                   │
│                                                              │
│    Why? One complete transaction finishes only after SELL.   │
├──────────────────────────────────────────────────────────────┤
│ COMPLEXITY                                                   │
│                                                              │
│ Time:  O(n × 2 × (k+1)) = O(nk)                              │
│ Space: O(n × 2 × (k+1)) = O(nk)                              │
│        + O(n) recursion stack                                │
└──────────────────────────────────────────────────────────────┘

*/

********************************************APPROACH 2nd(TABULATION)*****************************************************

class Solution {// TIME COMPLEXITY  : O(n × 2 × k) = O(nk)              SPACE COMPLEXITY : O(n × 2 × k) = O(nk) 
public:
    int maxProfit(int k, vector<int>& prices) {

        int n = prices.size();

        // dp[i][buy][cap] represents the maximum profit
        // we can make starting from day i.
        //
        // i   = Current day.
        // buy = 1 -> We are allowed to BUY a stock.
        // buy = 0 -> We already own a stock and can SELL it.
        // cap = Number of transactions still available.

        vector<vector<vector<int>>> dp(n + 1,vector<vector<int>>(2, vector<int>(k + 1, 0)));

        // BASE CASE:
        // dp[n][0][cap] = 0
        // dp[n][1][cap] = 0
        //
        // When i == n, all days are finished.
        // Therefore, we cannot perform any more transactions.
        // So maximum profit is 0 for both buy states.
        //
        // Also, dp[i][buy][0] = 0 because no transactions
        // are remaining.
        //
        // Since we initialized the entire DP table with 0,
        // all these base cases are already handled.

        // Traverse days in reverse because our current state
        // depends on the next day's results (i + 1).
        for(int i = n - 1; i >= 0; i--)
        {
            // Calculate both possible states:
            // buy = 0 -> We can SELL.
            // buy = 1 -> We can BUY.
            for(int buy = 0; buy < 2; buy++)
            {
                // Try every possible number of remaining transactions.
                // cap starts from 1 because cap = 0 is our base case.
                for(int cap = 1; cap <= k; cap++)
                {
                    int profit = 0;

                    // CASE 1: We are allowed to BUY.
                    if(buy)
                    {
                        // TAKE (BUY):
                        // Buy the stock today.
                        // Subtract today's price from profit.
                        // Tomorrow we will be in SELL state (buy = 0).
                        // cap remains unchanged because buying alone
                        // does not complete a transaction.
                        int take = -prices[i] + dp[i + 1][0][cap];

                        // NOT TAKE (SKIP):
                        // Do not buy the stock today.
                        // Move to the next day.
                        // We are still allowed to BUY.
                        // cap remains unchanged.
                        int notTake = dp[i + 1][1][cap];

                        // Choose the option that gives maximum profit.
                        profit = max(take, notTake);
                    }

                    // CASE 2: We already own a stock.
                    // Now we can SELL it or continue holding it.
                    else
                    {
                        // SELL:
                        // Sell the stock today.
                        // Add today's price to our profit.
                        // Tomorrow we can BUY again (buy = 1).
                        // One complete transaction is finished,
                        // so decrease cap by 1.
                        int sell = prices[i] + dp[i + 1][1][cap - 1];

                        // NOT SELL (SKIP):
                        // Do not sell the stock today.
                        // Continue holding the stock.
                        // Tomorrow we remain in SELL state (buy = 0).
                        // cap remains unchanged.
                        int notSell = dp[i + 1][0][cap];

                        // Choose the option that gives maximum profit.
                        profit = max(sell, notSell);
                    }

                    // Store the maximum profit for the current state.
                    dp[i][buy][cap] = profit;
                }
            }
        }

        // Start from day 0.
        // Initially, we are allowed to BUY (buy = 1).
        // We have all k transactions available.
        return dp[0][1][k];
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│       LEETCODE 188 – BEST TIME TO BUY AND SELL STOCK IV      │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: TABULATION (BOTTOM-UP 3D DP)                       │
│                                                              │
│ GOAL: Maximize profit using AT MOST k transactions.          │
│ One transaction = BUY + SELL.                                │
├──────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                  │
│                                                              │
│    dp[i][buy][cap]                                           │
│                                                              │
│    i   = Current day we are processing.                      │
│    buy = 1 → We are allowed to BUY a stock.                  │
│          0 → We already own a stock and can SELL it.         │
│    cap = Number of complete transactions still available.    │
│                                                              │
│    dp[i][buy][cap] stores the maximum profit we can          │
│    achieve from day i onwards with the given state.          │
├──────────────────────────────────────────────────────────────┤
│ 2. BASE CASES                                                │
│                                                              │
│    dp[n][0][cap] = 0                                         │
│    dp[n][1][cap] = 0                                         │
│                                                              │
│    Reason: All days are finished, so no more profit          │
│    can be generated.                                         │
│                                                              │
│    dp[i][buy][0] = 0                                         │
│                                                              │
│    Reason: No transactions are left, so we cannot            │
│    complete another BUY + SELL operation.                    │
│                                                              │
│    Initialization: Entire DP table is filled with 0.         │
├──────────────────────────────────────────────────────────────┤
│ 3. BUY STATE (buy == 1)                                      │
│                                                              │
│    We are allowed to buy a stock. Two choices:               │
│                                                              │
│    A) TAKE (BUY):                                            │
│       • Buy stock at today's price.                          │
│       • Subtract prices[i] from profit.                      │
│       • Tomorrow we move to SELL state (buy = 0).            │
│       • cap remains SAME because buying doesn't complete     │
│         a transaction.                                       │
│                                                              │
│       take = -prices[i] + dp[i+1][0][cap]                    │
│                                                              │
│    B) NOT TAKE (SKIP):                                       │
│       • Don't buy today.                                     │
│       • Move to the next day.                                │
│       • We are still allowed to BUY (buy = 1).               │
│       • cap remains SAME.                                    │
│                                                              │
│       notTake = dp[i+1][1][cap]                              │
│                                                              │
│    FINAL:                                                    │
│       dp[i][1][cap] = max(take, notTake)                     │
├──────────────────────────────────────────────────────────────┤
│ 4. SELL STATE (buy == 0)                                     │
│                                                              │
│    We already own a stock. Two choices:                      │
│                                                              │
│    A) SELL:                                                  │
│       • Sell the stock at today's price.                     │
│       • Add prices[i] to profit.                             │
│       • Tomorrow we can BUY again (buy = 1).                 │
│       • cap decreases by 1 because one complete              │
│         transaction (BUY + SELL) is finished.                │
│                                                              │
│       sell = prices[i] + dp[i+1][1][cap-1]                   │
│                                                              │
│    B) NOT SELL (SKIP):                                       │
│       • Don't sell today.                                    │
│       • Continue holding the stock.                          │
│       • Remain in SELL state (buy = 0).                      │
│       • cap remains SAME because no transaction is finished. │
│                                                              │
│       notSell = dp[i+1][0][cap]                              │
│                                                              │
│    FINAL:                                                    │
│       dp[i][0][cap] = max(sell, notSell)                     │
├──────────────────────────────────────────────────────────────┤
│ 5. LOOP DIRECTIONS                                           │
│                                                              │
│    i   : n-1 → 0                                             │
│          Reverse traversal because current day depends       │
│          on the next day (i+1).                              │
│                                                              │
│    buy : 0 → 1                                               │
│          Calculate both possible states.                     │
│                                                              │
│    cap : 1 → k                                               │
│          Start from 1 because cap = 0 is already a base case.│
├──────────────────────────────────────────────────────────────┤
│ 6. MOST IMPORTANT OBSERVATION                                │
│                                                              │
│    BUY  → Subtract stock price → cap remains SAME.           │
│    SELL → Add stock price → cap decreases by 1.              │
│                                                              │
│    Why? A transaction is counted only after SELL.            │
│                                                              │
│    SKIP → No action completed → cap remains SAME.            │
├──────────────────────────────────────────────────────────────┤
│ 7. FINAL ANSWER                                              │
│                                                              │
│    return dp[0][1][k];                                       │
│                                                              │
│    Start from day 0.                                         │
│    Initially we are allowed to BUY (buy = 1).                │
│    We have all k transactions available.                     │
├──────────────────────────────────────────────────────────────┤
│ 8. COMPLEXITY                                                │
│                                                              │
│    Time:  O(n × 2 × (k+1)) = O(nk)                           │
│    Space: O(n × 2 × (k+1)) = O(nk)                           │
│                                                              │
│    3D DP dimensions = (n+1) × 2 × (k+1)                      │
└──────────────────────────────────────────────────────────────┘

*/
