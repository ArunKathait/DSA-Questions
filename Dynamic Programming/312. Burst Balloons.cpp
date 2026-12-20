***********************************************APPROACH 1st(MEMOIZATION)***************************************************

class Solution {// Time:  O(n³)         Space: O(n²) DP table + O(n) recursion stack
public:
    int solve(int i, int j, vector<int>& nums, vector<vector<int>>& dp)
    {
        // Base case:
        // If there are no balloons in this interval,
        // there are no coins to collect.
        if(i > j)
        {
            return 0;
        }

        // If we have already calculated the answer
        // for this interval [i, j], return the stored result.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        int ans = 0;

        // Try every balloon from i to j as the LAST balloon
        // to be burst in this interval.
        for(int k = i; k <= j; k++)
        {
            // Assume balloon k is the last balloon to burst.
            //
            // By this time, all balloons between i and j
            // except k have already been burst.
            //
            // Therefore, its remaining neighbors will be:
            // nums[i-1] on the left and nums[j+1] on the right.
            //
            // Coins earned by bursting balloon k:
            int coins = nums[k] * nums[i-1] * nums[j+1];

            // Calculate maximum coins by bursting
            // all balloons on the LEFT side of k first.
            int left = solve(i, k-1, nums, dp);

            // Calculate maximum coins by bursting
            // all balloons on the RIGHT side of k first.
            int right = solve(k+1, j, nums, dp);

            // Total coins =
            // Left interval coins + Right interval coins
            // + Coins earned by bursting k LAST.
            coins += left + right;

            // Try all possible choices of the last balloon
            // and keep the maximum coins.
            ans = max(ans, coins);
        }

        // Store the maximum answer for interval [i, j]
        // so that we don't calculate it again.
        return dp[i][j] = ans;
    }

    int maxCoins(vector<int>& nums)
    {
        int n = nums.size();

        // Add imaginary boundary balloons with value 1.
        // This avoids special handling of the first and last balloons.
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        // dp[i][j] represents the maximum coins
        // obtained by bursting all balloons from i to j.
        //
        // Initially -1 means the interval has not been calculated.
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, -1));

        // Find the maximum coins by bursting
        // all original balloons from index 1 to n.
        return solve(1, n, nums, dp);
    }
};

/*

┌──────────────────────────────────────────────────┐
│          BURST BALLOONS – LEETCODE 312           │
├──────────────────────────────────────────────────┤
│ Approach: Interval DP + Recursion + Memoization  │
│                                                  │
│ KEY OBSERVATION:                                 │
│ Instead of deciding which balloon to burst FIRST,│
│ decide which balloon to burst LAST.              │
│                                                  │
│ WHY LAST?                                        │
│ When k is burst last, all other balloons in the  │
│ current interval are already removed. Its left   │
│ and right neighbors are fixed.                   │
│                                                  │
│ DP STATE:                                        │
│ dp[i][j] = Maximum coins earned by bursting all  │
│ balloons from index i to j.                      │
│                                                  │
│ APPROACH:                                        │
│ 1. Add 1 at the beginning and end of the array.  │
│ 2. Try every k from i to j as the LAST balloon.  │
│ 3. Solve left interval: solve(i, k-1).           │
│ 4. Solve right interval: solve(k+1, j).          │
│ 5. Calculate coins for bursting k at the end.    │
│ 6. Add left + right + last coins.                │
│ 7. Take maximum among all possible k choices.    │
│                                                  │
│ TRANSITION:                                      │
│ dp[i][j] = max(left + right + last)              │
│                                                  │
│ Last Coins = nums[i-1] * nums[k] * nums[j+1]     │
│                                                  │
│ BASE CASE:                                       │
│ i > j  →  return 0 (No balloons left)            │
│                                                  │
│ MEMOIZATION:                                     │
│ If dp[i][j] != -1, return stored answer.         │
│ Otherwise calculate and store the result.        │
├──────────────────────────────────────────────────┤
│ COMPLEXITY:                                      │
│ Time:  O(n³)                                     │
│        O(n²) intervals × O(n) choices of k       │
│                                                  │
│ Space: O(n²) DP table + O(n) recursion stack     │
├──────────────────────────────────────────────────┤
│ REMEMBER:                                        │
│ LEFT SUBPROBLEM + RIGHT SUBPROBLEM + LAST BURST  │
│                                                  │
│ Every balloon gets a chance to be the LAST one.  │
│ Choose the one giving the maximum total coins.   │
└──────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)**************************************************

class Solution {// TIME:  O(n³)                       SPACE: O(n²)
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();

        // Add imaginary boundary balloons with value 1.
        // This avoids special handling of the first and last balloons.
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        // dp[i][j] = Maximum coins obtained by bursting
        // all balloons from index i to j.
        //
        // Initialize with 0 because an empty interval
        // (i > j) gives 0 coins.
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

        // Traverse i backwards because we need to calculate
        // smaller intervals before solving larger intervals.
        for(int i = n; i >= 1; i--)
        {
            // Try every possible ending index j.
            for(int j = 1; j <= n; j++)
            {
                // If i > j, the interval is empty.
                // No balloons to burst, so the answer is 0.
                if(i > j)
                {
                    continue;
                }

                int ans = 0;

                // Try every balloon k in [i, j]
                // as the LAST balloon to be burst.
                for(int k = i; k <= j; k++)
                {
                    // Assume balloon k is burst last.
                    //
                    // All other balloons in [i, j] are already
                    // burst, so its remaining neighbors are:
                    // nums[i-1] on the left and nums[j+1] on the right.
                    //
                    // Coins earned by bursting k last:
                    int coins = nums[k] * nums[i-1] * nums[j+1];

                    // Maximum coins obtained by bursting
                    // all balloons on the left side of k.
                    int left = dp[i][k-1];

                    // Maximum coins obtained by bursting
                    // all balloons on the right side of k.
                    int right = dp[k+1][j];

                    // Total coins =
                    // Left interval + Right interval + Last balloon.
                    coins += left + right;

                    // Try every possible last balloon
                    // and keep the maximum coins.
                    ans = max(ans, coins);
                }

                // Store the maximum coins for interval [i, j].
                dp[i][j] = ans;
            }
        }

        // Return the maximum coins obtained by bursting
        // all original balloons (indices 1 to n).
        return dp[1][n];
    }
};

/*

┌──────────────────────────────────────────────────────┐
│           BURST BALLOONS – LEETCODE 312              │
├──────────────────────────────────────────────────────┤
│ APPROACH: Interval DP (Bottom-Up Tabulation)         │
│                                                      │
│ KEY OBSERVATION:                                     │
│ Instead of choosing the first balloon to burst,      │
│ choose the LAST balloon to burst in an interval.     │
│                                                      │
│ WHY LAST?                                            │
│ When k is burst last, all other balloons in [i, j]   │
│ are already removed. Therefore, its remaining        │
│ neighbors are fixed: nums[i-1] and nums[j+1].        │
│                                                      │
│ DP STATE:                                            │
│ dp[i][j] = Maximum coins obtained by bursting all    │
│ balloons from index i to j.                          │
│                                                      │
│ INITIALIZATION:                                      │
│ Add 1 at the beginning and end of nums.              │
│ Initialize dp with 0 because an empty interval       │
│ (i > j) gives 0 coins.                               │
│                                                      │
│ TRANSITION / CHOICES:                                │
│ Try every k from i to j as the LAST balloon.         │
│                                                      │
│ 1. LEFT  = dp[i][k-1]                                │
│    Maximum coins from balloons left of k.            │
│                                                      │
│ 2. RIGHT = dp[k+1][j]                                │
│    Maximum coins from balloons right of k.           │
│                                                      │
│ 3. LAST  = nums[i-1] * nums[k] * nums[j+1]           │
│    Coins earned by bursting k after both sides.      │
│                                                      │
│ dp[i][j] = max(LEFT + RIGHT + LAST)                  │
│                                                      │
│ LOOP ORDER:                                          │
│ i = n → 1  (Reverse: smaller intervals first)        │
│ j = 1 → n  (Ending index)                            │
│ k = i → j  (Try every possible last balloon)         │
│                                                      │
│ BASE CASE:                                           │
│ i > j → 0 (No balloons left in the interval)         │
│                                                      │
│ FINAL ANSWER:                                        │
│ dp[1][n] = Maximum coins from all original balloons. │
├──────────────────────────────────────────────────────┤
│ COMPLEXITY:                                          │
│ TIME:  O(n³)                                         │
│        O(n²) intervals × O(n) choices of k.          │
│                                                      │
│ SPACE: O(n²)                                         │
│        2D DP table; no recursion stack.              │
├──────────────────────────────────────────────────────┤
│ REMEMBER:                                            │
│ LEFT SUBPROBLEM + RIGHT SUBPROBLEM + LAST BALLOON    │
│                                                      │
│ Every balloon gets a chance to be the LAST one.      │
│ Calculate the total coins for each choice and        │
│ take the maximum.                                    │
└──────────────────────────────────────────────────────┘

*/
