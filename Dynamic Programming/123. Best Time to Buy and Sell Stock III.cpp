**********************************************APPROACH 1st(MEMOIZATION)**************************************************

class Solution {// Time Complexity: O(n × 2 × 3) = O(n)             Space Complexity: O(n × 2 × 3) = O(n)
public:

    // index = Current day
    // n     = Total number of days
    // buy   = 1 means we can BUY
    //         0 means we have bought and can SELL
    // cap   = Number of transactions remaining
    // dp    = Stores already calculated answers
    int solve(int index, int n, int buy, vector<int>& prices, int cap, vector<vector<vector<int>>>& dp)
    {
        // BASE CASE:
        // If we have processed all days, we cannot make more profit.
        // If cap == 0, we have already completed 2 transactions.
        // So no more transactions are allowed.
        if(index >= n || cap == 0)
        {
            return 0;
        }

        // If this state has already been calculated,
        // return its stored answer.
        //
        // dp[index][buy][cap]
        // represents maximum profit from:
        // current day + current buy/sell permission + transactions left.
        if(dp[index][buy][cap] != -1)
        {
            return dp[index][buy][cap];
        }

        int profit = 0;

        // CASE 1: buy == 1
        // We are allowed to BUY a stock.
        if(buy)
        {
            // OPTION 1: BUY
            // Buying costs money, so subtract current price.
            //
            // index + 1 : Move to next day.
            // buy = 0   : After buying, we must SELL.
            // cap       : No transaction is completed yet.
            int take = -prices[index] + solve(index + 1, n, 0, prices, cap, dp);

            // OPTION 2: NOT BUY
            // Skip the current day.
            //
            // index + 1 : Move to next day.
            // buy = 1   : We are still allowed to BUY.
            // cap       : Transactions remaining stay the same.
            int notTake = solve(index + 1, n, 1, prices, cap, dp);

            // Select the choice that gives maximum profit.
            profit = max(take, notTake);
        }

        // CASE 2: buy == 0
        // We have already bought a stock.
        // Now we can either SELL it or wait.
        else
        {
            // OPTION 1: SELL
            // Selling gives us money, so add current price.
            //
            // index + 1 : Move to next day.
            // buy = 1   : After selling, we can BUY again.
            // cap - 1   : One complete transaction is finished.
            int sell = prices[index] + solve(index + 1, n, 1, prices, cap - 1, dp);

            // OPTION 2: NOT SELL
            // Skip the current day.
            //
            // index + 1 : Move to next day.
            // buy = 0   : We still have a stock to SELL.
            // cap       : No transaction is completed yet.
            int notSell = solve(index + 1, n, 0, prices, cap, dp);

            // Select the choice that gives maximum profit.
            profit = max(sell, notSell);
        }

        // Store the maximum profit for this state
        // so that we don't calculate it again.
        return dp[index][buy][cap] = profit;
    }


    int maxProfit(vector<int>& prices) {

        int n = prices.size();

        // 3D DP array:
        //
        // Dimension 1: n + 1
        //              Current day (0 to n)
        //
        // Dimension 2: 2
        //              buy = 0 or buy = 1
        //
        // Dimension 3: 3
        //              cap = 0, 1, 2
        //
        // Initially all values are -1 (not calculated).
        vector<vector<vector<int>>> dp(n + 1,vector<vector<int>>(2, vector<int>(3, -1)));

        // Initial state:
        // index = 0 : Start from the first day.
        // buy = 1   : Initially, we are allowed to BUY.
        // cap = 2   : We can complete at most 2 transactions.
        return solve(0, n, 1, prices, 2, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│          LEETCODE 123 - BEST TIME TO BUY AND SELL III        │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: 3D DP + MEMOIZATION                                │
│                                                              │
│ PROBLEM: At most 2 complete BUY + SELL transactions.         │
├──────────────────────────────────────────────────────────────┤
│ DP STATE:                                                    │
│ solve(index, buy, cap)                                       │
│                                                              │
│ index = Current day.                                         │
│ buy   = 1 → We are allowed to BUY.                           │
│         0 → We have bought and can SELL.                     │
│ cap   = Number of transactions still available.              │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│ CASE 1: buy == 1  (WE CAN BUY)                               │
│                                                              │
│ 1. TAKE (BUY):                                               │
│    -prices[index] + solve(index+1, 0, cap)                   │
│                                                              │
│    • Pay money, so subtract stock price.                     │
│    • Change buy = 0 because now we must SELL.                │
│    • cap remains same because transaction isn't complete.    │
│                                                              │
│ 2. NOT TAKE (SKIP):                                          │
│    solve(index+1, 1, cap)                                    │
│                                                              │
│    • Do nothing today.                                       │
│    • Move to next day.                                       │
│    • Still allowed to BUY.                                   │
│                                                              │
│    profit = max(take, notTake)                               │
├──────────────────────────────────────────────────────────────┤
│ CASE 2: buy == 0  (WE CAN SELL)                              │
│                                                              │
│ 1. SELL:                                                     │
│    prices[index] + solve(index+1, 1, cap-1)                  │
│                                                              │
│    • Earn money, so add stock price.                         │
│    • Change buy = 1 because we can BUY again.                │
│    • Decrease cap because BUY + SELL is completed.           │
│                                                              │
│ 2. NOT SELL (SKIP):                                          │
│    solve(index+1, 0, cap)                                    │
│                                                              │
│    • Do nothing today.                                       │
│    • Still holding the stock.                                │
│    • cap remains unchanged.                                  │
│                                                              │
│    profit = max(sell, notSell)                               │
├──────────────────────────────────────────────────────────────┤
│ BASE CASE:                                                   │
│                                                              │
│ index >= n → No days remaining, return 0.                    │
│ cap == 0   → No transactions remaining, return 0.            │
├──────────────────────────────────────────────────────────────┤
│ INITIAL CALL:                                                │
│ solve(0, n, 1, prices, 2, dp)                                │
│                                                              │
│ index = 0 → Start from first day.                            │
│ buy = 1   → Initially we can BUY.                            │
│ cap = 2   → Maximum 2 transactions allowed.                  │
├──────────────────────────────────────────────────────────────┤
│ DP ARRAY:                                                    │
│ dp[n+1][2][3]                                                │
│                                                              │
│ n+1 = Day states (0 to n).                                   │
│ 2   = Buy states (0, 1).                                     │
│ 3   = Cap states (0, 1, 2).                                  │
│                                                              │
│ COMPLEXITY:                                                  │
│ Time  = O(n × 2 × 3) = O(n)                                  │
│ Space = O(n × 2 × 3) = O(n)                                  │
│ Stack = O(n)                                                 │
├──────────────────────────────────────────────────────────────┤
│ MOST IMPORTANT:                                              │
│                                                              │
│ BUY  → Subtract price, buy becomes 0, cap unchanged.         │
│ SELL → Add price, buy becomes 1, cap decreases by 1.         │
│                                                              │
│ cap decreases ONLY on SELL because one complete              │
│ transaction consists of BUY + SELL.                          │
└──────────────────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(TABULATION)***************************************************

class Solution {// TIME:  O(n × 2 × 2) = O(n)        SPACE: O(n × 2 × 3) = O(n)
public:
    int maxProfit(vector<int>& prices) {

        // Total number of days.
        int n = prices.size();

        // Create a 3D DP array.
        //
        // dp[index][buy][cap]
        //
        // index = Current day (0 to n).
        // buy   = 1 means we are allowed to BUY.
        //         0 means we have bought and can SELL.
        // cap   = Number of transactions remaining (0, 1, 2).
        //
        // Initially all values are 0.
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(2, vector<int>(3, 0)));

        // BASE CASE:
        //
        // When index == n, no days are remaining.
        // Therefore, maximum profit is 0.
        //
        // When cap == 0, no transactions are remaining.
        // Therefore, maximum profit is also 0.
        //
        // Both base cases are already handled by initializing
        // the entire DP array with 0.
        dp[n][0][2] = 0;
        dp[n][1][2] = 0;

        // Start from the last day and move towards the first day.
        //
        // We move backwards because the current day's answer
        // depends on the next day's answer (dp[i + 1]).
        for(int i = n - 1; i >= 0; i--)
        {
            // Calculate both possible states:
            //
            // buy = 0 -> We have a stock and can SELL.
            // buy = 1 -> We are allowed to BUY a stock.
            for(int buy = 0; buy < 2; buy++)
            {
                // Calculate maximum profit when:
                //
                // cap = 1 -> One transaction remaining.
                // cap = 2 -> Two transactions remaining.
                //
                // We start from 1 because cap = 0 is a base case.
                // Also, selling decreases cap by 1, so cap
                // must not be 0 here (otherwise cap - 1 = -1).
                for(int cap = 1; cap < 3; cap++)
                {
                    int profit = 0;

                    // CASE 1: buy == 1
                    // We are allowed to BUY a stock.
                    if(buy)
                    {
                        // OPTION 1: BUY
                        //
                        // Subtract current stock price because
                        // buying requires spending money.
                        //
                        // i + 1 -> Move to the next day.
                        // buy = 0 -> Now we must SELL.
                        // cap remains same because buying alone
                        // does not complete a transaction.
                        int take = -prices[i] + dp[i + 1][0][cap];

                        // OPTION 2: SKIP BUYING
                        //
                        // Do nothing today and move to next day.
                        //
                        // i + 1 -> Next day.
                        // buy = 1 -> We are still allowed to BUY.
                        // cap remains unchanged.
                        int notTake = dp[i + 1][1][cap];

                        // Select the choice that gives maximum profit.
                        profit = max(take, notTake);
                    }

                    // CASE 2: buy == 0
                    // We have already bought a stock.
                    // Now we can either SELL it or skip the day.
                    else
                    {
                        // OPTION 1: SELL
                        //
                        // Add current stock price because selling
                        // gives us money.
                        //
                        // i + 1 -> Move to the next day.
                        // buy = 1 -> After selling, we can BUY again.
                        // cap - 1 -> One complete transaction
                        //             (BUY + SELL) is finished.
                        int sell = prices[i] + dp[i + 1][1][cap - 1];

                        // OPTION 2: SKIP SELLING
                        //
                        // Do nothing today and move to next day.
                        //
                        // i + 1 -> Next day.
                        // buy = 0 -> We still need to SELL.
                        // cap remains unchanged because
                        // no transaction has been completed.
                        int notSell = dp[i + 1][0][cap];

                        // Select the choice that gives maximum profit.
                        profit = max(sell, notSell);
                    }

                    // Store the maximum profit for the current state.
                    //
                    // This represents:
                    // Maximum profit starting from day i,
                    // with the given buy state and cap.
                    dp[i][buy][cap] = profit;
                }
            }
        }

        // FINAL ANSWER:
        //
        // i = 0   -> Start from the first day.
        // buy = 1 -> Initially, we are allowed to BUY.
        // cap = 2 -> We can complete at most 2 transactions.
        //
        // Return the maximum possible profit.
        return dp[0][1][2];
    }
};

/*

┌────────────────────────────────────────────────────────────────┐
│       LEETCODE 123 - BEST TIME TO BUY AND SELL STOCK III       │
├────────────────────────────────────────────────────────────────┤
│ APPROACH: 3D DP + TABULATION (BOTTOM-UP)                       │
│                                                                │
│ GOAL: Find maximum profit using AT MOST 2 transactions.        │
│       One transaction = BUY + SELL.                            │
├────────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                    │
│                                                                │
│    dp[index][buy][cap]                                         │
│                                                                │
│    index = Current day.                                        │
│    buy   = 1 → Allowed to BUY a stock.                         │
│            0 → Already bought, now allowed to SELL.            │
│    cap   = Number of complete transactions remaining.          │
│                                                                │
│    Possible cap values: 0, 1, 2.                               │
├────────────────────────────────────────────────────────────────┤
│ 2. WHEN buy == 1 (BUY STATE)                                   │
│                                                                │
│    We have two choices:                                        │
│                                                                │
│    A. TAKE (BUY):                                              │
│       -prices[index] + dp[index+1][0][cap]                     │
│                                                                │
│       • Subtract price because we spend money to BUY.          │
│       • Move to buy = 0 because next we must SELL.             │
│       • cap remains unchanged because transaction is           │
│         not completed until we SELL.                           │
│                                                                │
│    B. NOT TAKE (SKIP):                                         │
│       dp[index+1][1][cap]                                      │
│                                                                │
│       • Do not buy today.                                      │
│       • Move to next day, still allowed to BUY.                │
│       • cap remains unchanged.                                 │
│                                                                │
│    dp[index][1][cap] = max(take, notTake)                      │
├────────────────────────────────────────────────────────────────┤
│ 3. WHEN buy == 0 (SELL STATE)                                  │
│                                                                │
│    We have two choices:                                        │
│                                                                │
│    A. SELL:                                                    │
│       prices[index] + dp[index+1][1][cap-1]                    │
│                                                                │
│       • Add price because we receive money by SELLING.         │
│       • Move to buy = 1 because we can BUY again.              │
│       • cap decreases by 1 because one complete transaction    │
│         (BUY + SELL) is now finished.                          │
│                                                                │
│    B. NOT SELL (SKIP):                                         │
│       dp[index+1][0][cap]                                      │
│                                                                │
│       • Do not sell today.                                     │
│       • Move to next day, still need to SELL.                  │
│       • cap remains unchanged.                                 │
│                                                                │
│    dp[index][0][cap] = max(sell, notSell)                      │
├────────────────────────────────────────────────────────────────┤
│ 4. BASE CASE                                                   │
│                                                                │
│    dp[n][buy][cap] = 0                                         │
│    • All days are finished, so no more profit is possible.     │
│                                                                │
│    dp[index][buy][0] = 0                                       │
│    • No transactions remaining, so no more profit is possible. │
│                                                                │
│    Both are handled by initializing the DP array with 0.       │
├────────────────────────────────────────────────────────────────┤
│ 5. LOOP DIRECTION                                              │
│                                                                │
│    for(index = n-1; index >= 0; index--)                       │
│    • Reverse traversal because current state depends on        │
│      dp[index+1].                                              │
│                                                                │
│    for(buy = 0; buy < 2; buy++)                                │
│    • Calculate both BUY and SELL states.                       │
│                                                                │
│    for(cap = 1; cap < 3; cap++)                                │
│    • Calculate cap = 1 and cap = 2.                            │
│    • Skip cap = 0 because it is already a base case.           │
├────────────────────────────────────────────────────────────────┤
│ 6. DP ARRAY                                                    │
│                                                                │
│    dp[n+1][2][3]                                               │
│                                                                │
│    n+1 = Days (0 to n).                                        │
│    2   = Buy states (0 and 1).                                 │
│    3   = Cap states (0, 1 and 2).                              │
├────────────────────────────────────────────────────────────────┤
│ 7. FINAL ANSWER                                                │
│                                                                │
│    return dp[0][1][2];                                         │
│                                                                │
│    index = 0 → Start from first day.                           │
│    buy = 1   → Initially allowed to BUY.                       │
│    cap = 2   → At most 2 transactions available.               │
├────────────────────────────────────────────────────────────────┤
│ 8. COMPLEXITY                                                  │
│                                                                │
│    TIME:  O(n × 2 × 2) = O(n)                                  │
│    SPACE: O(n × 2 × 3) = O(n)                                  │
│                                                                │
├────────────────────────────────────────────────────────────────┤
│ 9. MOST IMPORTANT POINTS                                       │
│                                                                │
│    BUY  → Subtract price, buy becomes 0, cap unchanged.        │
│    SELL → Add price, buy becomes 1, cap decreases by 1.        │
│                                                                │
│    TAKE vs NOT TAKE → Always choose maximum profit.            │
│                                                                │
│    cap decreases ONLY on SELL, not on BUY.                     │
└────────────────────────────────────────────────────────────────┘

*/
