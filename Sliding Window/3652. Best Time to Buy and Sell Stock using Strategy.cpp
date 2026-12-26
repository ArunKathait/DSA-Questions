
class Solution {// TIME COMPLEXITY  : O(N)                    SPACE COMPLEXITY : O(N)
public:
    typedef long long ll;

    long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) {
        int n = prices.size();

        // Stores the original profit for each day.
        // strategy[i]:
        //  1  -> Buy/Sell strategy gives +prices[i]
        //  0  -> No transaction gives 0
        // -1  -> Gives -prices[i]
        vector<int> profit(n);

        ll totalProfit = 0;

        // Calculate the original profit over all days.
        for(int i = 0; i < n; i++)
        {
            profit[i] = prices[i] * strategy[i];

            // Add each day's profit to the total profit.
            totalProfit += profit[i];
        }

        // Maximum additional profit we can obtain
        // by modifying a window of length k.
        ll maxGain = 0;

        int i = 0;  // Left pointer of sliding window.
        int j = 0;  // Right pointer of sliding window.

        // Profit of the modified window.
        ll modifiedWindowProfit = 0;

        // Profit of the original window.
        ll originalWindowProfit = 0;

        while(j < n)
        {
            // Add the current day's original profit
            // to the original window.
            originalWindowProfit += profit[j];

            // The first k/2 days of the modified window
            // have strategy = 0, so their profit becomes 0.
            //
            // The second k/2 days have strategy = 1,
            // so their profit becomes prices[j].
            //
            // Therefore, start adding prices only when
            // the second half of the window begins.
            if(j - i + 1 > k/2)
            {
                modifiedWindowProfit += prices[j];
            }

            // If window size exceeds k, shrink it.
            if(j - i + 1 > k)
            {
                // Remove the outgoing day's original profit.
                originalWindowProfit -= profit[i];

                // Remove the price contribution of the
                // outgoing day from the second half.
                //
                // i + k/2 represents the first index
                // of the second half of the old window.
                modifiedWindowProfit -= prices[i + k/2];

                // Move the left pointer forward.
                i++;
            }

            // We have a complete window of size k.
            if(j - i + 1 == k)
            {
                // Additional profit =
                // Modified window profit - Original window profit.
                ll currentDiff = modifiedWindowProfit - originalWindowProfit;

                // Keep the maximum additional profit.
                maxGain = max(maxGain, currentDiff);
            }

            // Expand the window by moving right pointer.
            j++;
        }

        // Final answer =
        // Original total profit + maximum additional profit.
        return totalProfit + maxGain;
    }
};

/*

┌─────────────────────────────────────────────────────────────────┐
│       MAXIMUM PROFIT WITH STRATEGY MODIFICATION                 │
├─────────────────────────────────────────────────────────────────┤
│ APPROACH: Sliding Window + Two Window Sums                      │
├─────────────────────────────────────────────────────────────────┤
│ 1. ORIGINAL PROFIT                                              │
│    profit[i] = prices[i] * strategy[i]                          │
│    totalProfit = Sum of original profits                        │
│                                                                 │
│ 2. WINDOW MODIFICATION (SIZE K)                                 │
│    First K/2 elements -> strategy = 0 (profit = 0)              │
│    Last K/2 elements  -> strategy = 1 (profit = price)          │
│                                                                 │
│ 3. MAINTAIN TWO WINDOW SUMS                                     │
│    originalWindowProfit = Original profit of all K days         │
│    modifiedWindowProfit = Sum of prices in second half          │
│                                                                 │
│ 4. WINDOW EXPANSION                                             │
│    Add profit[j] to originalWindowProfit                        │
│    If window size > K/2, add prices[j] to modified sum          │
│                                                                 │
│ 5. WINDOW SHRINKING (SIZE > K)                                  │
│    Remove profit[i] from original sum                           │
│    Remove prices[i + K/2] from modified sum                     │
│    Move i forward                                               │
│                                                                 │
│ 6. CALCULATE ADDITIONAL GAIN                                    │
│    gain = modifiedWindowProfit - originalWindowProfit           │
│    maxGain = max(maxGain, gain)                                 │
│                                                                 │
│ 7. FINAL ANSWER                                                 │
│    totalProfit + maxGain                                        │
├─────────────────────────────────────────────────────────────────┤
│ KEY OBSERVATION:                                                │
│ Maintain original and modified sums instead of recalculating    │
│ profit for every window. Each window update takes O(1).         │
├─────────────────────────────────────────────────────────────────┤
│ COMPLEXITY ANALYSIS                                             │
│ Time Complexity  : O(N)                                         │
│   -> Both pointers traverse the array at most once.             │
│                                                                 │
│ Space Complexity : O(N)                                         │
│   -> Profit array stores original profit for every day.         │
│                                                                 │
│ Optimized Space  : O(1)                                         │
│   -> Remove profit array and calculate prices[i] * strategy[i]  │
│      directly whenever needed.                                  │
├─────────────────────────────────────────────────────────────────┤
│ IMPORTANT FORMULA                                               │
│                                                                 │
│ Answer = Original Total Profit + Maximum Additional Gain        │
│                                                                 │
│ TC: O(N)                  SC: O(N), Optimized SC: O(1)          │
└─────────────────────────────────────────────────────────────────┘

*/
