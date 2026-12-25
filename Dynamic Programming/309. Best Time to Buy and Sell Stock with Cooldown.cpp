****************************************************APPROACH 1st(MEMOIZATION)********************************************

class Solution {// Time Complexity: O(N)            Space Complexity: O(N) --> DP + Recursion Stack
public:
    int solve(int index, int n, vector<int>& prices, int buy, vector<vector<int>>& dp)
    {
        // Base case:
        // If we have processed all days, no more profit can be made.
        if(index >= n)
        {
            return 0;
        }

        // If the answer for this (index, buy) state
        // is already calculated, return it.
        if(dp[index][buy] != -1)
        {
            return dp[index][buy];
        }

        int profit = 0;

        // CASE 1: We are allowed to BUY a stock.
        if(buy)
        {
            // Option 1: BUY the stock today.
            // We spend money, so subtract today's price.
            // After buying, we cannot buy again.
            // Therefore, next state is buy = 0.
            int take = -prices[index] + solve(index + 1, n, prices, 0, dp);

            // Option 2: DO NOT BUY today.
            // Move to the next day and remain in the buying state.
            int notTake = solve(index + 1, n, prices, 1, dp);

            // Choose whichever option gives maximum profit.
            profit = max(take, notTake);
        }

        // CASE 2: We already have a stock.
        else
        {
            // Option 1: SELL the stock today.
            // We receive today's price, so add it to profit.
            // After selling, we skip the next day (cooldown).
            // Therefore, move to index + 2.
            // We can buy again after the cooldown.
            int sell = prices[index] + solve(index + 2, n, prices, 1, dp);

            // Option 2: DO NOT SELL today.
            // Keep holding the stock and move to the next day.
            int notSell = solve(index + 1, n, prices, 0, dp);

            // Choose whichever option gives maximum profit.
            profit = max(sell, notSell);
        }

        // Store the calculated answer in DP and return it.
        return dp[index][buy] = profit;
    }

    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        // dp[index][buy]
        // index = Current day.
        // buy = 1 means we can buy a stock.
        // buy = 0 means we already have a stock and can sell it.
        //
        // Initially, all states are -1 (not calculated).
        vector<vector<int>> dp(n + 1, vector<int>(2, -1));

        // Start from day 0.
        // Initially, we are allowed to buy.
        return solve(0, n, prices, 1, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│       LEETCODE 309 – BEST TIME TO BUY AND SELL STOCK         │
│                       WITH COOLDOWN                          │
├──────────────────────────────────────────────────────────────┤
│ Approach: Recursion + Memoization (2D DP)                    │
├──────────────────────────────────────────────────────────────┤
│ DP STATE:                                                    │
│   dp[index][buy]                                             │
│   index = Current day                                        │
│   buy = 1 → We are allowed to buy a stock                    │
│   buy = 0 → We already own a stock; we can sell it           │
├──────────────────────────────────────────────────────────────┤
│ CASE 1: buy == 1 (We don't own a stock)                      │
│                                                              │
│   TAKE: Buy today's stock                                    │
│         -prices[index] + solve(index+1, 0)                   │
│                                                              │
│   NOT TAKE: Skip buying today                                │
│             solve(index+1, 1)                                │
│                                                              │
│   profit = max(take, notTake)                                │
├──────────────────────────────────────────────────────────────┤
│ CASE 2: buy == 0 (We already own a stock)                    │
│                                                              │
│   SELL: Sell today's stock                                   │
│         prices[index] + solve(index+2, 1)                    │
│                                                              │
│   NOT SELL: Continue holding the stock                       │
│             solve(index+1, 0)                                │
│                                                              │
│   profit = max(sell, notSell)                                │
├──────────────────────────────────────────────────────────────┤
│ COOLDOWN CONDITION:                                          │
│                                                              │
│   After selling, skip the next day.                          │
│   Therefore, use index + 2 instead of index + 1.             │
│                                                              │
│   Example:                                                   │
│   Day 1 → Buy                                                │
│   Day 2 → Sell                                               │
│   Day 3 → Cooldown (Cannot Buy)                              │
│   Day 4 → Buy allowed again                                  │
├──────────────────────────────────────────────────────────────┤
│ BASE CASE:                                                   │
│   index >= n → return 0                                      │
│   No days left means no more profit can be earned.           │
├──────────────────────────────────────────────────────────────┤
│ MEMOIZATION:                                                 │
│   dp[index][buy] stores the maximum profit for that state.   │
│   Avoids calculating the same state repeatedly.              │
├──────────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                                  │
│   Time  : O(N) → 2 states per day, each computed once.       │
│   Space : O(N) → DP array + O(N) recursion stack.            │
└──────────────────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)**************************************************

class Solution {// TIME:  O(N)                                SPACE: O(N) → DP table
public:
    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        // dp[i][buy] represents the maximum profit we can earn
        // starting from day i until the last day.
        //
        // buy = 1 → We are allowed to BUY a stock.
        // buy = 0 → We already own a stock and can SELL it.
        //
        // We use n + 2 rows because selling jumps to i + 2
        // due to the one-day cooldown.
        //
        // Initialize all states with 0.
        vector<vector<int>> dp(n + 2, vector<int>(2, 0));

        // BASE CASE:
        // When we reach day n, no days are left.
        // Therefore, no more profit can be earned.
        dp[n][0] = 0;
        dp[n][1] = 0;

        // Traverse days backwards, from the last day to day 0.
        // We calculate future states first because the current
        // state depends on i + 1 and i + 2.
        for(int i = n - 1; i >= 0; i--)
        {
            // Calculate both states for every day:
            // buy = 0 and buy = 1.
            for(int buy = 0; buy < 2; buy++)
            {
                int profit = 0;

                // CASE 1: buy == 1
                // We don't currently own a stock.
                // We have two choices: BUY or SKIP.
                if(buy)
                {
                    // OPTION 1: BUY today's stock.
                    // Pay today's price, so subtract prices[i].
                    // After buying, we move to the next day
                    // in the state where we own a stock (buy = 0).
                    int take = -prices[i] + dp[i + 1][0];

                    // OPTION 2: DO NOT BUY today.
                    // Move to the next day and remain allowed to buy.
                    int notTake = dp[i + 1][1];

                    // Choose the option that gives maximum profit.
                    profit = max(take, notTake);
                }

                // CASE 2: buy == 0
                // We already own a stock.
                // We have two choices: SELL or HOLD.
                else
                {
                    // OPTION 1: SELL today's stock.
                    // Receive today's price, so add prices[i].
                    // After selling, we must skip the next day
                    // because of the cooldown.
                    // Therefore, jump to day i + 2.
                    // After cooldown, we are allowed to buy again.
                    int sell = prices[i] + dp[i + 2][1];

                    // OPTION 2: DO NOT SELL today.
                    // Continue holding the stock and move
                    // to the next day with buy = 0.
                    int notSell = dp[i + 1][0];

                    // Choose the option that gives maximum profit.
                    profit = max(sell, notSell);
                }

                // Store the maximum profit for the current state.
                dp[i][buy] = profit;
            }
        }

        // Start from day 0.
        // Initially, we don't own any stock, so buying is allowed.
        return dp[0][1];
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│       LEETCODE 309 – STOCK WITH COOLDOWN                     │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: Bottom-Up DP (Tabulation)                          │
├──────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                  │
│                                                              │
│    dp[i][buy] = Maximum profit possible from day i onwards.  │
│                                                              │
│    i   = Current day                                         │
│    buy = 1 → We don't own stock; we can BUY.                 │
│    buy = 0 → We already own stock; we can SELL or HOLD.      │
├──────────────────────────────────────────────────────────────┤
│ 2. BASE CASE                                                 │
│                                                              │
│    dp[n][0] = 0                                              │
│    dp[n][1] = 0                                              │
│                                                              │
│    When i == n, all days are completed.                      │
│    No more transactions are possible, so profit = 0.         │
│                                                              │
│    Use n + 2 rows because selling accesses dp[i + 2].        │
├──────────────────────────────────────────────────────────────┤
│ 3. LOOP DIRECTION                                            │
│                                                              │
│    for(i = n-1; i >= 0; i--)                                 │
│                                                              │
│    Start from the last day and move backwards.               │
│    Current state depends on future states i+1 and i+2.       │
├──────────────────────────────────────────────────────────────┤
│ 4. CASE 1: buy == 1 (BUYING STATE)                           │
│                                                              │
│    We currently don't own any stock.                         │
│    We have two choices:                                      │
│                                                              │
│    TAKE: Buy today's stock.                                  │
│          -prices[i] + dp[i+1][0]                             │
│                                                              │
│          -prices[i] → Money spent to buy stock.              │
│          dp[i+1][0] → Future profit after buying.            │
│                                                              │
│    NOT TAKE: Skip buying today.                              │
│              dp[i+1][1]                                      │
│                                                              │
│              Move to next day, still allowed to buy.         │
│                                                              │
│    dp[i][1] = max(take, notTake)                             │
├──────────────────────────────────────────────────────────────┤
│ 5. CASE 2: buy == 0 (SELLING STATE)                          │
│                                                              │
│    We already own a stock.                                   │
│    We have two choices:                                      │
│                                                              │
│    SELL: Sell today's stock.                                 │
│          prices[i] + dp[i+2][1]                              │
│                                                              │
│          prices[i] → Money received after selling.           │
│          dp[i+2][1] → Future profit after cooldown.          │
│                                                              │
│    NOT SELL: Hold the stock.                                 │
│              dp[i+1][0]                                      │
│                                                              │
│              Move to next day, continue holding stock.       │
│                                                              │
│    dp[i][0] = max(sell, notSell)                             │
├──────────────────────────────────────────────────────────────┤
│ 6. COOLDOWN CONDITION                                        │
│                                                              │
│    After selling, we MUST skip the next day.                 │
│                                                              │
│    Example:                                                  │
│    Day 1 → Buy                                               │
│    Day 2 → Sell                                              │
│    Day 3 → Cooldown (Cannot Buy)                             │
│    Day 4 → Buy allowed again                                 │
│                                                              │
│    Therefore, SELL uses i+2 instead of i+1.                  │
├──────────────────────────────────────────────────────────────┤
│ 7. FINAL ANSWER                                              │
│                                                              │
│    return dp[0][1];                                          │
│                                                              │
│    Start from day 0 with no stock in hand.                   │
│    Initially, we are allowed to buy.                         │
├──────────────────────────────────────────────────────────────┤
│ 8. COMPLEXITY                                                │
│                                                              │
│    TIME:  O(N)                                               │
│    Two states per day, each calculated once.                 │
│                                                              │
│    SPACE: O(N)                                               │
│    DP table of (N+2) × 2.                                    │
└──────────────────────────────────────────────────────────────┘

*/
