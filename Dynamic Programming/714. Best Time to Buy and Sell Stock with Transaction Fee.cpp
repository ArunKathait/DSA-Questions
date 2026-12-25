************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// TIME: O(n)              SPACE: O(n) DP + O(n) recursion stack
public:
    int solve(int index, int n, vector<int>& prices, int buy, int fee, vector<vector<int>>& dp)
    {
        // BASE CASE:
        // If we have processed all days, no more transactions are possible.
        // Therefore, the maximum additional profit is 0.
        if(index >= n)
        {
            return 0;
        }

        // If we have already calculated the answer for this state,
        // return the stored result instead of solving it again.
        //
        // dp[index][buy]:
        // Stores the maximum profit starting from 'index'
        // when our current buying/selling state is 'buy'.
        if(dp[index][buy] != -1)
        {
            return dp[index][buy];
        }

        // Stores the maximum profit we can earn from the current day.
        int profit = 0;

        // CASE 1: buy == 1
        // We currently DO NOT hold any stock.
        // Therefore, we have two choices:
        if(buy)
        {
            // CHOICE 1: BUY today's stock.
            // Buying costs us prices[index], so subtract its price.
            // After buying, we now hold the stock.
            // Therefore, next state becomes buy = 0.
            int take = -prices[index] + solve(index + 1, n, prices, 0, fee, dp);

            // CHOICE 2: SKIP buying today.
            // We do not buy anything, so our state remains buy = 1.
            int notTake = solve(index + 1, n, prices, 1, fee, dp);

            // Choose whichever option gives maximum profit.
            profit = max(take, notTake);
        }
        else
        {
            // CASE 2: buy == 0
            // We ALREADY HOLD a stock.
            // Therefore, we have two choices:

            // CHOICE 1: SELL today's stock.
            // We receive prices[index] when selling.
            // Subtract the transaction fee because every sale costs fee.
            // After selling, we no longer hold a stock.
            // Therefore, next state becomes buy = 1.
            int sell = prices[index] - fee + solve(index + 1, n, prices, 1, fee, dp);

            // CHOICE 2: DO NOT SELL today.
            // Continue holding the stock.
            // Therefore, state remains buy = 0.
            int notSell = solve(index + 1, n, prices, 0, fee, dp);

            // Choose whichever option gives maximum profit.
            profit = max(sell, notSell);
        }

        // Store the calculated answer for this state
        // so that we don't calculate it again.
        return dp[index][buy] = profit;
    }

    int maxProfit(vector<int>& prices, int fee) {

        int n = prices.size();

        // DP dimensions:
        // n + 1 rows = days (including the base case).
        // 2 columns = two possible states (buy = 0 or buy = 1).
        //
        // Initialize with -1 because -1 means the state
        // has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(2, -1));

        // Start from day 0.
        // Initially buy = 1 because we don't hold any stock
        // and are allowed to buy.
        return solve(0, n, prices, 1, fee, dp);
    }
};

/*

┌────────────────────────────────────────────────────────────┐
│       LEETCODE 714 – STOCK WITH TRANSACTION FEE            │
├────────────────────────────────────────────────────────────┤
│ APPROACH: Recursion + Memoization (DP)                     │
├────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                │
│                                                            │
│ solve(index, buy) = Maximum profit we can earn from        │
│                     current day (index) to last day.       │
│                                                            │
│ buy = 1 → We DON'T have stock. We can BUY or SKIP.         │
│ buy = 0 → We HAVE stock. We can SELL or HOLD.              │
├────────────────────────────────────────────────────────────┤
│ 2. WHEN buy == 1 (STOCK NOT IN HAND)                       │
│                                                            │
│ We have two choices:                                       │
│                                                            │
│ TAKE (BUY):                                                │
│ - Buy stock at today's price.                              │
│ - Money goes out, so subtract prices[index].               │
│ - Now we have stock, so next state becomes buy = 0.        │
│                                                            │
│ take = -prices[index] + solve(index+1, 0)                  │
│                                                            │
│ NOT TAKE (SKIP):                                           │
│ - Don't buy today.                                         │
│ - We still don't have stock.                               │
│ - State remains buy = 1.                                   │
│                                                            │
│ notTake = solve(index+1, 1)                                │
│                                                            │
│ dp[index][1] = max(take, notTake)                          │
├────────────────────────────────────────────────────────────┤
│ 3. WHEN buy == 0 (STOCK ALREADY IN HAND)                   │
│                                                            │
│ We have two choices:                                       │
│                                                            │
│ SELL:                                                      │
│ - Sell stock at today's price.                             │
│ - Receive prices[index].                                   │
│ - Pay transaction fee, so subtract fee.                    │
│ - Now we don't have stock, so next state becomes buy = 1.  │
│                                                            │
│ sell = prices[index] - fee + solve(index+1, 1)             │
│                                                            │
│ NOT SELL (HOLD):                                           │
│ - Don't sell today.                                        │
│ - Continue holding the stock.                              │
│ - State remains buy = 0.                                   │
│                                                            │
│ notSell = solve(index+1, 0)                                │
│                                                            │
│ dp[index][0] = max(sell, notSell)                          │
├────────────────────────────────────────────────────────────┤
│ 4. BASE CASE                                               │
│                                                            │
│ if(index >= n) return 0;                                   │
│                                                            │
│ All days are completed, so no future profit is possible.   │
├────────────────────────────────────────────────────────────┤
│ 5. MEMOIZATION                                             │
│                                                            │
│ dp[index][buy] stores the answer for each state.           │
│ If already calculated, return dp[index][buy].              │
│ Otherwise calculate and store the maximum profit.          │
├────────────────────────────────────────────────────────────┤
│ 6. INITIAL CALL                                            │
│                                                            │
│ solve(0, n, prices, 1, fee, dp)                            │
│                                                            │
│ Start from day 0. Initially we don't hold any stock,       │
│ so we are allowed to BUY (buy = 1).                        │
├────────────────────────────────────────────────────────────┤
│ COMPLEXITY                                                 │
│ Time:  O(n)                                                │
│ Space: O(n) DP + O(n) recursion stack                      │
├────────────────────────────────────────────────────────────┤
│ KEY POINT                                                  │
│ Buy  → Subtract stock price                                │
│ Sell → Add stock price and SUBTRACT transaction fee        │
│ Skip/Hold → No immediate profit change                     │
└────────────────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)*************************************************

class Solution {// TIME: O(n)                     SPACE: O(n)
public:
    int maxProfit(vector<int>& prices, int fee) {

        int n = prices.size();

        // dp[i][buy] stores the maximum profit we can earn
        // starting from day 'i' until the last day.
        //
        // buy = 1 -> We DON'T have stock.
        //            We can BUY or SKIP.
        //
        // buy = 0 -> We ALREADY have stock.
        //            We can SELL or HOLD.
        //
        // n + 1 rows:
        // n days + 1 extra row for the base case.
        //
        // 2 columns:
        // Two possible states: buy = 0 and buy = 1.
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));


        // BASE CASE:
        // When i == n, all days are completed.
        // No more buying or selling is possible.
        // Therefore, future profit is 0 in both states.

        dp[n][0] = 0;  // We have stock, but no days are left.
        dp[n][1] = 0;  // We don't have stock, and no days are left.


        // OUTER LOOP:
        // Start from the last day and move towards day 0.
        //
        // Why backwards?
        // Because dp[i][buy] depends on dp[i + 1].
        // So, we must calculate the next day's answer first.
        for(int i = n - 1; i >= 0; i--)
        {

            // INNER LOOP:
            // Calculate the answer for both possible states.
            //
            // buy = 0 -> We have stock, so we can SELL or HOLD.
            // buy = 1 -> We don't have stock, so we can BUY or SKIP.
            for(int buy = 0; buy < 2; buy++)
            {
                // Stores the maximum profit for the current day
                // and the current buying/selling state.
                int profit = 0;


                // CASE 1: buy == 1
                // We DON'T have stock in hand.
                // We have two choices: BUY or SKIP.
                if(buy)
                {
                    // CHOICE 1: BUY today's stock.
                    // Subtract today's price because we spend money.
                    // After buying, we HAVE stock.
                    // Therefore, next state becomes buy = 0.
                    int take = -prices[i] + dp[i + 1][0];

                    // CHOICE 2: SKIP buying today.
                    // We don't buy anything.
                    // We still DON'T have stock.
                    // Therefore, next state remains buy = 1.
                    int notTake = dp[i + 1][1];

                    // Select the choice that gives maximum profit.
                    profit = max(take, notTake);
                }

                // CASE 2: buy == 0
                // We ALREADY have stock in hand.
                // We have two choices: SELL or HOLD.
                else
                {
                    // CHOICE 1: SELL today's stock.
                    // Receive today's price.
                    // Subtract transaction fee because every sale
                    // requires paying the fee.
                    // After selling, we DON'T have stock.
                    // Therefore, next state becomes buy = 1.
                    int sell = prices[i] - fee + dp[i + 1][1];

                    // CHOICE 2: HOLD the stock.
                    // Don't sell today.
                    // We continue holding the stock.
                    // Therefore, next state remains buy = 0.
                    int notSell = dp[i + 1][0];

                    // Select the choice that gives maximum profit.
                    profit = max(sell, notSell);
                }

                // Store the calculated maximum profit for this day
                // and this particular state (buy).
                dp[i][buy] = profit;
            }
        }

        // Initially, we are on day 0 and don't have any stock.
        // Therefore, we start with buy = 1.
        // dp[0][1] gives our maximum possible profit.
        return dp[0][1];
    }
};

/*

┌──────────────────────────────────────────────────────────────────┐
│       LEETCODE 714 – STOCK WITH TRANSACTION FEE                  │
├──────────────────────────────────────────────────────────────────┤
│ APPROACH: TABULATION (BOTTOM-UP DP)                              │
├──────────────────────────────────────────────────────────────────┤
│ 1. DP STATE                                                      │
│                                                                  │
│ dp[i][buy] = Maximum profit we can earn from day i               │
│              until the last day, given the current state.        │
│                                                                  │
│ i   → Current day we are processing.                             │
│ buy → Tells us whether we can BUY or need to SELL.               │
│                                                                  │
│ buy = 1 → We DON'T have stock in hand.                           │
│          We can BUY a stock or SKIP buying.                      │
│                                                                  │
│ buy = 0 → We ALREADY have stock in hand.                         │
│          We can SELL the stock or HOLD it.                       │
├──────────────────────────────────────────────────────────────────┤
│ 2. DP ARRAY                                                      │
│                                                                  │
│ vector<vector<int>> dp(n+1, vector<int>(2,0));                   │
│                                                                  │
│ n+1 rows → n days + 1 extra row for the base case.               │
│ 2 columns → Two possible states (buy=0 and buy=1).               │
│                                                                  │
│ Each cell stores the maximum future profit for that state.       │
├──────────────────────────────────────────────────────────────────┤
│ 3. BASE CASE                                                     │
│                                                                  │
│ dp[n][0] = 0;                                                    │
│ dp[n][1] = 0;                                                    │
│                                                                  │
│ When i == n:                                                     │
│ • All available days have been processed.                        │
│ • No more buying or selling is possible.                         │
│ • Therefore, future profit = 0 in both states.                   │
│                                                                  │
│ Both values are already initialized to 0.                        │
├──────────────────────────────────────────────────────────────────┤
│ 4. LOOP ORDER                                                    │
│                                                                  │
│ for(int i=n-1; i>=0; i--)                                        │
│                                                                  │
│ • Start from the last day and move towards day 0.                │
│ • We calculate the current day's answer using the next day.      │
│ • Therefore, the next day's DP values must be ready first.       │
│                                                                  │
│ for(int buy=0; buy<2; buy++)                                     │
│                                                                  │
│ • Calculate both possible states for every day.                  │
│ • buy=0 → Calculate SELL/HOLD state.                             │
│ • buy=1 → Calculate BUY/SKIP state.                              │
├──────────────────────────────────────────────────────────────────┤
│ 5. WHEN buy == 1 (DON'T HAVE STOCK)                              │
│                                                                  │
│ We have two choices:                                             │
│                                                                  │
│ A. TAKE (BUY TODAY)                                              │
│                                                                  │
│ • Purchase stock at today's price.                               │
│ • Subtract prices[i] because money goes out.                     │
│ • After buying, we HAVE stock.                                   │
│ • Therefore, next state becomes buy=0.                           │
│                                                                  │
│ take = -prices[i] + dp[i+1][0]                                   │
│                                                                  │
│ B. NOT TAKE (SKIP TODAY)                                         │
│                                                                  │
│ • Don't purchase stock today.                                    │
│ • We still DON'T have stock.                                     │
│ • Therefore, next state remains buy=1.                           │
│                                                                  │
│ notTake = dp[i+1][1]                                             │
│                                                                  │
│ FINAL DECISION:                                                  │
│                                                                  │
│ dp[i][1] = max(take, notTake)                                    │
│                                                                  │
│ Choose whichever option gives maximum future profit.             │
├──────────────────────────────────────────────────────────────────┤
│ 6. WHEN buy == 0 (ALREADY HAVE STOCK)                            │
│                                                                  │
│ We have two choices:                                             │
│                                                                  │
│ A. SELL TODAY                                                    │
│                                                                  │
│ • Sell the stock at today's price.                               │
│ • Receive prices[i].                                             │
│ • Subtract fee because every completed sale costs a fee.         │
│ • After selling, we DON'T have stock.                            │
│ • Therefore, next state becomes buy=1.                           │
│                                                                  │
│ sell = prices[i] - fee + dp[i+1][1]                              │
│                                                                  │
│ B. NOT SELL (HOLD TODAY)                                         │
│                                                                  │
│ • Don't sell the stock today.                                    │
│ • Continue holding the stock.                                    │
│ • We STILL have stock.                                           │
│ • Therefore, next state remains buy=0.                           │
│                                                                  │
│ notSell = dp[i+1][0]                                             │
│                                                                  │
│ FINAL DECISION:                                                  │
│                                                                  │
│ dp[i][0] = max(sell, notSell)                                    │
│                                                                  │
│ Choose whichever option gives maximum future profit.             │
├──────────────────────────────────────────────────────────────────┤
│ 7. UNDERSTAND THE DP TRANSITIONS                                 │
│                                                                  │
│ ACTION       CURRENT STATE       NEXT STATE       PROFIT         │
│ ──────────────────────────────────────────────────────────────── │
│ BUY          buy=1               buy=0            -prices[i]     │
│ SKIP         buy=1               buy=1            0              │
│ SELL         buy=0               buy=1            prices[i]-fee  │
│ HOLD         buy=0               buy=0            0              │
│                                                                  │
│ BUY  → Money goes out, so subtract stock price.                  │
│ SELL → Money comes in, but transaction fee is deducted.          │
│ SKIP → No transaction, no immediate profit change.               │
│ HOLD → No transaction, no immediate profit change.               │
├──────────────────────────────────────────────────────────────────┤
│ 8. WHY dp[i+1]?                                                  │
│                                                                  │
│ dp[i][1] uses: dp[i+1][0] and dp[i+1][1].                        │
│ dp[i][0] uses: dp[i+1][1] and dp[i+1][0].                        │
│                                                                  │
│ i+1 means the next day.                                          │
│ We first calculate the next day's profit and then use it         │
│ to calculate today's maximum profit.                             │
│                                                                  │
│ That's why we iterate from n-1 down to 0.                        │
├──────────────────────────────────────────────────────────────────┤
│ 9. FINAL ANSWER                                                  │
│                                                                  │
│ return dp[0][1];                                                 │
│                                                                  │
│ • Start from day 0.                                              │
│ • Initially, we don't own any stock.                             │
│ • Therefore, our initial state is buy=1.                         │
│ • dp[0][1] contains the maximum possible profit.                 │
├──────────────────────────────────────────────────────────────────┤
│ 10. COMPLEXITY                                                   │
│                                                                  │
│ TIME:  O(n)                                                      │
│        n days × 2 states = 2n operations.                        │
│                                                                  │
│ SPACE: O(n)                                                      │
│        DP table contains (n+1) × 2 elements.                     │
├──────────────────────────────────────────────────────────────────┤
│ KEY TAKEAWAY                                                     │
│                                                                  │
│ Every day, make two choices based on the current state.          │
│ Calculate both choices and keep the maximum profit.              │
│                                                                  │
│ BUY  = -price                                                    │
│ SELL = +price - fee                                              │
│ SKIP / HOLD = No immediate transaction                           │
│                                                                  │
│ State changes only after BUY or SELL.                            │
└──────────────────────────────────────────────────────────────────┘

*/

*********************************************APPROACH 3rd(OPTIMAL --> GREEDY)****************************************

class Solution {// TIME COMPLEXITY:  O(n)               SPACE COMPLEXITY: O(1)
public:
    int maxProfit(vector<int>& prices, int fee) {

        int n = prices.size();

        // Assume we buy the stock on the first day.
        // buyPrice stores our effective buying price.
        int buyPrice = prices[0];

        // Stores the total profit earned from completed transactions.
        int profit = 0;

        // Start from day 1 because day 0 is our initial buying day.
        for(int i = 1; i < n; i++)
        {
            // CASE 1: Current price is lower than buyPrice.
            if(prices[i] < buyPrice)
            {
                // We have found a cheaper price.
                // So update buyPrice because buying at a lower
                // price can give us more profit in the future.
                buyPrice = prices[i];
            }

            // CASE 2: Selling today gives us profit even after
            // paying the transaction fee.
            else if(prices[i] > buyPrice + fee)
            {
                // Calculate the profit from selling today's stock.
                // Selling price - buying price - transaction fee.
                profit += prices[i] - buyPrice - fee;

                // IMPORTANT:
                // Adjust buyPrice by subtracting the fee.
                //
                // Why?
                // Suppose we bought at 1 and sold at 8 with fee 2.
                // Profit = 8 - 1 - 2 = 5.
                //
                // Now set buyPrice = 8 - 2 = 6.
                //
                // If price increases to 9, additional profit becomes:
                // 9 - 6 - 2 = 1.
                //
                // Total profit = 5 + 1 = 6.
                // This is equal to buying at 1 and selling at 9
                // with only one transaction fee:
                // 9 - 1 - 2 = 6.
                //
                // Thus, we avoid counting the fee twice
                // for a continuous upward price movement.
                buyPrice = prices[i] - fee;
            }
        }

        // Return the maximum total profit.
        return profit;
    }
};

/*


┌──────────────────────────────────────────────────────────────┐
│       APPROACH: GREEDY                                       │
├──────────────────────────────────────────────────────────────┤
│ VARIABLES:                                                   │
│                                                              │
│ buyPrice = Effective buying price.                           │
│            Initially, prices[0].                             │
│                                                              │
│ profit   = Total profit earned from transactions.            │
│            Initially, 0.                                     │
├──────────────────────────────────────────────────────────────┤
│ STEP 1: TRAVERSE THE ARRAY                                   │
│                                                              │
│ Start from i = 1 because day 0 is our initial buying day.    │
│ Check each day's stock price and decide whether to update    │
│ the buying price or earn profit by selling.                  │
├──────────────────────────────────────────────────────────────┤
│ STEP 2: CHECK IF A CHEAPER BUYING PRICE IS AVAILABLE         │
│                                                              │
│ if(prices[i] < buyPrice)                                     │
│                                                              │
│    buyPrice = prices[i];                                     │
│                                                              │
│ LOGIC:                                                       │
│ • Today's price is lower than our effective buying price.    │
│ • Buying at a lower price can increase future profit.        │
│ • So update buyPrice to today's price.                       │
├──────────────────────────────────────────────────────────────┤
│ STEP 3: CHECK IF WE CAN SELL PROFITABLY                      │
│                                                              │
│ else if(prices[i] > buyPrice + fee)                          │
│                                                              │
│    profit += prices[i] - buyPrice - fee;                     │
│                                                              │
│ LOGIC:                                                       │
│ • Selling price must be greater than buying price + fee.     │
│ • Otherwise, there is no positive profit after the fee.      │
│ • If profitable, calculate net profit and add it to total.   │
├──────────────────────────────────────────────────────────────┤
│ STEP 4: ADJUST THE BUYING PRICE                              │
│                                                              │
│    buyPrice = prices[i] - fee;                               │
│                                                              │
│ WHY?                                                         │
│ • We have already accounted for the transaction fee.         │
│ • Subtracting fee adjusts our effective buying price.        │
│ • If price continues increasing, we can count the additional │
│   profit without charging the fee twice.                     │
│ • This is an accounting adjustment, NOT an actual purchase.  │
├──────────────────────────────────────────────────────────────┤
│ EXAMPLE:                                                     │
│                                                              │
│ prices = [1, 8, 4, 9], fee = 2                               │
│                                                              │
│ 1. Buy at 1, sell at 8:                                      │
│    Profit = 8 - 1 - 2 = 5                                    │
│    Adjust buyPrice = 8 - 2 = 6                               │
│                                                              │
│ 2. Price falls to 4:                                         │
│    4 < 6, so update buyPrice = 4                             │
│                                                              │
│ 3. Price rises to 9:                                         │
│    Profit = 9 - 4 - 2 = 3                                    │
│                                                              │
│ TOTAL PROFIT = 5 + 3 = 8                                     │
├──────────────────────────────────────────────────────────────┤
│ FINAL ANSWER: profit                                         │
│                                                              │
│ TIME COMPLEXITY:  O(n)  → Traverse prices once.              │
│ SPACE COMPLEXITY: O(1)  → Only two variables are used.       │
├──────────────────────────────────────────────────────────────┤
│ KEY TAKEAWAY:                                                │
│                                                              │
│ PRICE DECREASES → Find a cheaper buying opportunity.         │
│ PRICE INCREASES → Sell if profit covers the fee.             │
│ AFTER SELLING   → Adjust buyPrice by subtracting the fee.    │
└──────────────────────────────────────────────────────────────┘

*/
