**************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// Time:O(n × 2) = O(n)    Space:O(n × 2) = O(n) DP + recursion stack 
public:

    int solve(int index, int n, vector<int>& prices, int buy, vector<vector<int>>& dp)
    {
        // BASE CASE:
        // If we have crossed the last day,
        // no more transactions are possible.
        // So, no additional profit.
        if(index >= n)
        {
            return 0;
        }

        // If we have already calculated the answer
        // for this index and buy state, return it.
        if(dp[index][buy] != -1)
        {
            return dp[index][buy];
        }

        // Stores the maximum profit for current state.
        int profit = 0;

        // CASE 1: buy == 1
        // We currently don't have a stock.
        // We have two choices:
        if(buy)
        {
            // TAKE:
            // Buy today's stock.
            // Buying costs money, so subtract today's price.
            // After buying, we now have a stock in hand.
            // Therefore, next state will be buy = 0.
            int take = -prices[index] + solve(index + 1, n, prices, 0, dp);

            // NOT TAKE:
            // Don't buy today's stock.
            // Move to the next day.
            // We still don't have a stock, so buy remains 1.
            int notTake = solve(index + 1, n, prices, 1, dp);

            // Choose whichever option gives maximum profit.
            profit = max(take, notTake);
        }

        // CASE 2: buy == 0
        // We already have a stock in hand.
        // We have two choices:
        else
        {
            // SELL:
            // Sell the stock at today's price.
            // Selling gives us money, so add today's price.
            // After selling, we no longer have a stock.
            // Therefore, next state will be buy = 1.
            int sell = prices[index] + solve(index + 1, n, prices, 1, dp);

            // NOT SELL:
            // Keep holding the stock.
            // Move to the next day.
            // We still have a stock, so buy remains 0.
            int notSell = solve(index + 1, n, prices, 0, dp);

            // Choose whichever option gives maximum profit.
            profit = max(sell, notSell);
        }

        // Store the calculated maximum profit in DP
        // for this index and buy state.
        return dp[index][buy] = profit;
    }

    int maxProfit(vector<int>& prices)
    {
        int n = prices.size();

        // DP dimensions:
        // n + 1 rows for days.
        // 2 columns for buy = 0 and buy = 1.
        // -1 means the state has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(2, -1));

        // Start from day 0.
        // Initially, we don't have any stock,
        // so we are allowed to buy (buy = 1).
        return solve(0, n, prices, 1, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│          LEETCODE 122 – BEST TIME TO BUY & SELL II       │
├──────────────────────────────────────────────────────────┤
│ APPROACH: DP + MEMOIZATION                               │
├──────────────────────────────────────────────────────────┤
│ 1. DP STATE                                              │
│    solve(index, buy)                                     │
│    • index = Current day.                                │
│    • buy = 1 → No stock in hand, BUY is allowed.         │
│    • buy = 0 → Stock in hand, SELL is allowed.           │
├──────────────────────────────────────────────────────────┤
│ 2. BASE CASE                                             │
│    if(index >= n) return 0;                              │
│    • No days left, so no more profit can be earned.      │
├──────────────────────────────────────────────────────────┤
│ 3. WHEN buy == 1 (NO STOCK IN HAND)                      │
│                                                          │
│    TAKE: Buy today's stock.                              │
│    -prices[index] + solve(index+1, 0)                    │
│    • Subtract price because buying costs money.          │
│    • Next state = 0 because we now hold stock.           │
│                                                          │
│    NOT TAKE: Skip buying.                                │
│    solve(index+1, 1)                                     │
│    • Move to next day without buying.                    │
│    • Next state remains 1.                               │
│                                                          │
│    profit = max(take, notTake)                           │
├──────────────────────────────────────────────────────────┤
│ 4. WHEN buy == 0 (STOCK IN HAND)                         │
│                                                          │
│    SELL: Sell today's stock.                             │
│    prices[index] + solve(index+1, 1)                     │
│    • Add price because selling earns money.              │
│    • Next state = 1 because stock is sold.               │
│                                                          │
│    NOT SELL: Hold the stock.                             │
│    solve(index+1, 0)                                     │
│    • Don't sell, continue holding stock.                 │
│    • Next state remains 0.                               │
│                                                          │
│    profit = max(sell, notSell)                           │
├──────────────────────────────────────────────────────────┤
│ 5. MEMOIZATION                                           │
│    dp[index][buy]                                        │
│    • Stores maximum profit for each day and state.       │
│    • -1 means state is not calculated yet.               │
├──────────────────────────────────────────────────────────┤
│ 6. INITIAL CALL                                          │
│    solve(0, n, prices, 1, dp)                            │
│    • Start from day 0.                                   │
│    • Initially, we have no stock.                        │
│    • Therefore, buying is allowed (buy = 1).             │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY                                               │
│ Time:  O(n × 2) = O(n)                                   │
│ Space: O(n × 2) + O(n) recursion stack                   │
└──────────────────────────────────────────────────────────┘

*/

***************************************************APPROACH 2nd(TABULATION)***********************************************

class Solution {// TIME:  O(n × 2) = O(n)                            SPACE: O(n × 2) = O(n)
public:
    int maxProfit(vector<int>& prices) {

        // Total number of days.
        int n = prices.size();

        // DP table:
        // Rows represent days (0 to n).
        // Columns represent two possible states:
        // buy = 0 → We have a stock and can SELL.
        // buy = 1 → We don't have a stock and can BUY.
        //
        // n + 1 rows because we need an extra row
        // for the base case (when no days are left).
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));

        // BASE CASE:
        // When index == n, no days are left.
        // Therefore, we cannot make any more profit.
        dp[n][1] = 0;
        dp[n][0] = 0;

        // Traverse days backwards because our current
        // state depends on the next day's result (i + 1).
        for(int i = n - 1; i >= 0; i--)
        {
            // Calculate both possible states:
            // buy = 0 and buy = 1.
            for(int buy = 0; buy <= 1; buy++)
            {
                // Stores the maximum profit for current state.
                int profit = 0;

                // CASE 1: buy == 1
                // We don't have any stock in hand.
                // We can either BUY today's stock or SKIP.
                if(buy)
                {
                    // TAKE:
                    // Buy today's stock.
                    // Subtract today's price because buying costs money.
                    // After buying, we have stock in hand.
                    // So the next state becomes buy = 0.
                    int take = -prices[i] + dp[i + 1][0];

                    // NOT TAKE:
                    // Skip buying today's stock.
                    // Move to the next day.
                    // We still don't have stock.
                    // So the next state remains buy = 1.
                    int notTake = dp[i + 1][1];

                    // Choose the option that gives maximum profit.
                    profit = max(take, notTake);
                }

                // CASE 2: buy == 0
                // We already have a stock in hand.
                // We can either SELL today's stock or HOLD it.
                else
                {
                    // SELL:
                    // Sell the stock at today's price.
                    // Add today's price because selling earns money.
                    // After selling, we don't have stock.
                    // So the next state becomes buy = 1.
                    int sell = prices[i] + dp[i + 1][1];

                    // NOT SELL:
                    // Don't sell today's stock.
                    // Continue holding the stock.
                    // So the next state remains buy = 0.
                    int notSell = dp[i + 1][0];

                    // Choose the option that gives maximum profit.
                    profit = max(sell, notSell);
                }

                // Store the calculated maximum profit
                // for the current day and current buy state.
                dp[i][buy] = profit;
            }
        }

        // Initially, we start from day 0.
        // We don't have any stock, so buying is allowed (buy = 1).
        // Return the maximum possible profit.
        return dp[0][1];
    }
};

/*

┌────────────────────────────────────────────────────────────┐
│       LEETCODE 122 – BEST TIME TO BUY AND SELL STOCK II    │
├────────────────────────────────────────────────────────────┤
│ APPROACH: DP + TABULATION (BOTTOM-UP)                      │
├────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                │
│    dp[index][buy]                                          │
│                                                            │
│    Stores maximum profit possible from current day         │
│    (index) until the last day, based on the buy state.     │
│                                                            │
│    buy = 1 → No stock in hand → BUY is allowed.            │
│    buy = 0 → Stock in hand    → SELL is allowed.           │
├────────────────────────────────────────────────────────────┤
│ 2. BASE CASE                                               │
│    dp[n][0] = 0                                            │
│    dp[n][1] = 0                                            │
│                                                            │
│    When index == n, no days are left.                      │
│    Therefore, no more profit can be earned.                │
│                                                            │
│    We use n+1 rows to store this extra base-case row.      │
├────────────────────────────────────────────────────────────┤
│ 3. WHEN buy == 1 (NO STOCK IN HAND)                        │
│                                                            │
│    We have two choices:                                    │
│                                                            │
│    TAKE (BUY):                                             │
│    -prices[index] + dp[index+1][0]                         │
│    • Pay money to buy today's stock.                       │
│    • Subtract price because money is spent.                │
│    • Now stock is in hand, so next state = 0.              │
│                                                            │
│    NOT TAKE (SKIP):                                        │
│    dp[index+1][1]                                          │
│    • Don't buy today's stock.                              │
│    • Move to next day without stock.                       │
│    • Next state remains 1.                                 │
│                                                            │
│    dp[index][1] = max(take, notTake)                       │
│    Choose whichever gives maximum profit.                  │
├────────────────────────────────────────────────────────────┤
│ 4. WHEN buy == 0 (STOCK IN HAND)                           │
│                                                            │
│    We have two choices:                                    │
│                                                            │
│    SELL:                                                   │
│    prices[index] + dp[index+1][1]                          │
│    • Sell the stock at today's price.                      │
│    • Add price because money is received.                  │
│    • Stock is no longer in hand, so next state = 1.        │
│                                                            │
│    NOT SELL (HOLD):                                        │
│    dp[index+1][0]                                          │
│    • Don't sell today's stock.                             │
│    • Continue holding the stock.                           │
│    • Next state remains 0.                                 │
│                                                            │
│    dp[index][0] = max(sell, notSell)                       │
│    Choose whichever gives maximum profit.                  │
├────────────────────────────────────────────────────────────┤
│ 5. WHY DO WE USE TWO LOOPS?                                │
│                                                            │
│    OUTER LOOP:                                             │
│    index = n-1 to 0                                        │
│    • Memoization uses index+1.                             │
│    • Current day depends on the next day.                  │
│    • Therefore, calculate backwards.                       │
│                                                            │
│    INNER LOOP:                                             │
│    buy = 0 to 1                                            │
│    • Calculate both possible states for every day.         │
│    • buy=0 calculates SELL/HOLD.                           │
│    • buy=1 calculates BUY/SKIP.                            │
├────────────────────────────────────────────────────────────┤
│ 6. FINAL ANSWER                                            │
│    return dp[0][1];                                        │
│                                                            │
│    • Start from day 0.                                     │
│    • Initially, we don't own any stock.                    │
│    • Therefore, buying is allowed (buy=1).                 │
│    • Return maximum profit from this starting state.       │
├────────────────────────────────────────────────────────────┤
│ 7. MEMOIZATION → TABULATION                                │
│                                                            │
│    solve(index, buy)  → dp[index][buy]                     │
│    solve(index+1, 0)  → dp[index+1][0]                     │
│    solve(index+1, 1)  → dp[index+1][1]                     │
│    Base case          → Initialize last row with 0         │
│    Recursion          → Loops                              │
│                                                            │
├────────────────────────────────────────────────────────────┤
│ COMPLEXITY                                                 │
│ Time:  O(n × 2) = O(n)                                     │
│ Space: O(n × 2) = O(n)                                     │
└────────────────────────────────────────────────────────────┘

*/

************************************************APPROACH 3rd(GREEDY -> OPTIMAL)*******************************************

class Solution {// Time Complexity:  O(n)                           Space Complexity: O(1)
public:
    int maxProfit(vector<int>& prices) {

        // Total number of days.
        int n = prices.size();

        // Stores the total profit earned from all transactions.
        int profit = 0;

        // Start from day 1 because we need to compare
        // the current day's price with the previous day's price.
        for(int i = 1; i < n; i++)
        {
            // Check whether the stock price increased
            // compared to the previous day.
            if(prices[i] > prices[i - 1])
            {
                // If the price increased, we can earn profit
                // by buying on the previous day and selling today.
                //
                // Profit = Selling Price - Buying Price
                //
                // Add this positive difference to our total profit.
                profit += (prices[i] - prices[i - 1]);
            }

            // If the current price is less than or equal to
            // the previous day's price, we skip this day.
            // Because no positive profit can be earned
            // from this price difference.
        }

        // Return the maximum total profit.
        return profit;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          LEETCODE 122 – BEST TIME TO BUY & SELL II   │
├──────────────────────────────────────────────────────┤
│ Approach: Greedy                                     │
├──────────────────────────────────────────────────────┤
│ CORE IDEA:                                           │
│ Collect every positive consecutive price difference. │
├──────────────────────────────────────────────────────┤
│ LOOP:                                                │
│ for(int i = 1; i < n; i++)                           │
│                                                      │
│ Start from index 1 because we compare the current    │
│ day's price with the previous day's price.           │
├──────────────────────────────────────────────────────┤
│ CONDITION:                                           │
│ if(prices[i] > prices[i-1])                          │
│                                                      │
│ If current price is greater than previous price,     │
│ we have an opportunity to earn profit.               │
├──────────────────────────────────────────────────────┤
│ PROFIT CALCULATION:                                  │
│ profit += prices[i] - prices[i-1];                   │
│                                                      │
│ Selling Price - Buying Price                         │
│ Add the positive difference to total profit.         │
├──────────────────────────────────────────────────────┤
│ OTHERWISE:                                           │
│ If prices[i] <= prices[i-1], skip that difference.   │
│ No positive profit can be earned.                    │
├──────────────────────────────────────────────────────┤
│ EXAMPLE:                                             │
│ prices = [7, 1, 5, 3, 6, 4]                          │
│                                                      │
│ 7 → 1 : Skip                                         │
│ 1 → 5 : +4                                           │
│ 5 → 3 : Skip                                         │
│ 3 → 6 : +3                                           │
│ 6 → 4 : Skip                                         │
│                                                      │
│ Total Profit = 4 + 3 = 7                             │
├──────────────────────────────────────────────────────┤
│ WHY GREEDY WORKS:                                    │
│ (5 - 1) = (3 - 1) + (5 - 3)                          │
│                                                      │
│ Capturing each positive increase gives the same      │
│ profit as buying at the beginning and selling at     │
│ the end of a continuous increasing sequence.         │
├──────────────────────────────────────────────────────┤
│ FINAL ANSWER: return profit;                         │
├──────────────────────────────────────────────────────┤
│ Time Complexity:  O(n)                               │
│ Space Complexity: O(1)                               │
└──────────────────────────────────────────────────────┘

*/
