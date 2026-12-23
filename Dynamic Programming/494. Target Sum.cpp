************************************************APPROACH 1st(MEMOIZATION)***************************************************

class Solution {// Time:  O(n × 2001)                      Space: O(n × 2001) + O(n) recursion stack
public:
    int solve(int index, int n, int currentSum, vector<int>& nums, int &target,
    vector<vector<int>>& dp)
    {
        // BASE CASE:
        // We have assigned either '+' or '-' to every element.
        // Now check whether the final sum is equal to the target.
        //
        // If equal, this is one valid way.
        // Otherwise, this combination is not valid.
        if(index >= n)
        {
            return currentSum == target;
        }

        // MEMOIZATION:
        // dp[index][currentSum + 1000] stores the number of ways
        // to reach the target using elements from 'index' onwards,
        // when the sum calculated so far is 'currentSum'.
        //
        // We add 1000 because currentSum can be negative.
        // This shifts the range [-1000, 1000] to [0, 2000].
        if(dp[index][currentSum + 1000] != -1)
        {
            return dp[index][currentSum + 1000];
        }

        // CHOICE 1: Assign '+' to the current element.
        // Add nums[index] to our current sum.
        int add = solve(index + 1, n, currentSum + nums[index], nums, target, dp);

        // CHOICE 2: Assign '-' to the current element.
        // Subtract nums[index] from our current sum.
        int subtract = solve(index + 1, n, currentSum - nums[index], nums, target, dp);

        // TOTAL WAYS:
        // Both choices are independent possibilities.
        // Add their results to get the total number of valid ways.
        //
        // Store the answer in DP so we don't solve the same
        // (index, currentSum) state again.
        return dp[index][currentSum + 1000] = add + subtract;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();

        // DP dimensions:
        // Rows: n + 1 (one for each index, including the base case).
        // Columns: 2001 (all possible sums from -1000 to +1000).
        //
        // Initially -1 means that a state has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(2001, -1));

        // Start from index 0 with currentSum = 0.
        // We need to count all ways to reach the given target.
        return solve(0, n, 0, nums, target, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│           TARGET SUM – MEMOIZATION (CURRENT SUM)         │
├──────────────────────────────────────────────────────────┤
│ APPROACH: Recursion + Memoization                        │
│                                                          │
│ CORE IDEA:                                               │
│ For every element, make 2 choices:                       │
│ Assign '+' (add it) OR assign '-' (subtract it).         │
│ Explore both choices and count valid combinations.       │
│                                                          │
│ DP STATE: dp[index][currentSum + 1000]                   │
│                                                          │
│ MEANING:                                                 │
│ Number of ways to reach target using remaining elements, │
│ starting from 'index', when the current sum is           │
│ already 'currentSum'.                                    │
│                                                          │
│ INITIAL STATE:                                           │
│ index = 0, currentSum = 0                                │
│ No elements have been processed yet.                     │
│                                                          │
│ TWO RECURSIVE CHOICES:                                   │
│                                                          │
│ 1. ADD:                                                  │
│    Include nums[index] with '+'                          │
│    Next sum = currentSum + nums[index]                   │
│                                                          │
│ 2. SUBTRACT:                                             │
│    Include nums[index] with '-'                          │
│    Next sum = currentSum - nums[index]                   │
│                                                          │
│ TRANSITION:                                              │
│ dp[index][currentSum + 1000] = add + subtract            │
│ Count valid ways from both choices.                      │
│                                                          │
│ BASE CASE: index == n                                    │
│ All elements have been used.                             │
│ Return 1 if currentSum == target, otherwise return 0.    │
│                                                          │
│ WHY +1000?                                               │
│ currentSum can be negative.                              │
│ Possible range = [-1000, +1000].                         │
│ Adding 1000 shifts it to DP columns [0, 2000].           │
│                                                          │
│ ANSWER: solve(0, n, 0, ...)                              │
├──────────────────────────────────────────────────────────┤
│ TIME:  O(n × 2001)                                       │
│ SPACE: O(n × 2001) DP + O(n) recursion stack             │
└──────────────────────────────────────────────────────────┘

*/

*************************************************APPROACH 2nd(TABULATION)************************************************

class Solution {// TIME:  O(n × 2001)                                    SPACE: O(n × 2001) 
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();

        // DP TABLE:
        // Rows represent the index of the current element.
        // Columns represent the currentSum.
        //
        // We use currentSum + 1000 because currentSum can be negative.
        // This converts the possible sum range [-1000, 1000]
        // into valid array indices [0, 2000].
        //
        // dp[index][currentSum + 1000] stores the number of ways
        // to reach the target using elements from 'index' to 'n-1',
        // assuming our current sum is already 'currentSum'.
        //
        // Initially, all values are 0 because no valid ways
        // have been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(2001, 0));


        // BASE CASE:
        // When index == n, it means we have processed all elements.
        //
        // At this point, we cannot make any more choices.
        // We have exactly ONE valid way if currentSum == target.
        //
        // For every other currentSum, the number of valid ways is 0.
        //
        // Therefore:
        // dp[n][target + 1000] = 1
        dp[n][target + 1000] = 1;


        // TABULATION:
        // We start from the last element and move towards the first.
        //
        // Why backwards?
        // To calculate dp[index], we need values from dp[index + 1].
        // Since we are moving backwards, the next row is already calculated.
        for(int index = n - 1; index >= 0; index--)
        {

            // Consider every possible currentSum from -1000 to +1000.
            //
            // We calculate the number of ways for each possible sum
            // at the current index.
            for(int currentSum = -1000; currentSum <= 1000; currentSum++)
            {
                // For the current element, we have two choices:
                //
                // 1. Assign '+' to nums[index].
                // 2. Assign '-' to nums[index].
                //
                // Initially, both choices contribute 0 ways.
                int add = 0;
                int subtract = 0;


                // CHOICE 1: ASSIGN '+'
                //
                // If we add the current element:
                // New currentSum = currentSum + nums[index].
                //
                // We move to the next index (index + 1).
                //
                // Before accessing the DP table, check whether
                // the new sum is within [-1000, 1000].
                if(currentSum + nums[index] >= -1000 && currentSum + nums[index] <= 1000)
                {
                    // Get the number of ways for the new sum
                    // from the already calculated next row.
                    //
                    // +1000 is used to convert the sum into a
                    // valid DP column index.
                    add = dp[index + 1][currentSum + nums[index] + 1000];
                }


                // CHOICE 2: ASSIGN '-'
                //
                // If we subtract the current element:
                // New currentSum = currentSum - nums[index].
                //
                // Again, move to the next index (index + 1).
                //
                // Check that the new sum stays within the DP range.
                if(currentSum - nums[index] >= -1000 && currentSum - nums[index] <= 1000)
                {
                    // Get the number of ways for this new sum
                    // from the next row.
                    subtract = dp[index + 1][currentSum - nums[index] + 1000];
                }


                // COMBINE BOTH CHOICES:
                //
                // Every valid combination must either:
                // 1. Add the current element.
                // 2. Subtract the current element.
                //
                // Therefore, total ways = add + subtract.
                //
                // Store the result in the current DP state.
                dp[index][currentSum + 1000] = add + subtract;
            }
        }


        // FINAL ANSWER:
        //
        // Initially, we have not processed any element.
        // Therefore:
        // index = 0
        // currentSum = 0
        //
        // The column for currentSum = 0 is 0 + 1000 = 1000.
        //
        // So dp[0][1000] contains the total number of ways
        // to assign '+' or '-' to all elements to reach target.
        return dp[0][1000];
    }
};

/*

┌────────────────────────────────────────────────────────────┐
│             TARGET SUM – TABULATION (BOTTOM-UP DP)         │
├────────────────────────────────────────────────────────────┤
│ CORE IDEA:                                                 │
│ Assign either '+' or '-' to every array element.           │
│ Count all combinations whose final sum equals target.      │
│                                                            │
│ DP STATE:                                                  │
│ dp[index][currentSum + 1000]                               │
│                                                            │
│ MEANING:                                                   │
│ Number of ways to reach target using elements from         │
│ index to n-1, when the sum calculated so far is currentSum.│
│                                                            │
│ WHY +1000?                                                 │
│ currentSum can range from -1000 to +1000.                  │
│ Adding 1000 converts negative sums into valid indices.     │
│ -1000 -> 0,  0 -> 1000,  +1000 -> 2000                     │
│                                                            │
│ BASE CASE:                                                 │
│ dp[n][target + 1000] = 1                                   │
│                                                            │
│ After processing all elements, we have one valid way       │
│ if currentSum == target. All other sums have 0 ways.       │
│                                                            │
│ LOOP ORDER:                                                │
│ index: n-1 -> 0                                            │
│ currentSum: -1000 -> +1000                                 │
│                                                            │
│ WHY BACKWARDS?                                             │
│ To calculate dp[index], we need dp[index + 1].             │
│ So we calculate the next row before the current row.       │
│                                                            │
│ TWO CHOICES FOR nums[index]:                               │
│                                                            │
│ 1. ADD (+):                                                │
│    newSum = currentSum + nums[index]                       │
│    add = dp[index+1][newSum + 1000]                        │
│                                                            │
│ 2. SUBTRACT (-):                                           │
│    newSum = currentSum - nums[index]                       │
│    subtract = dp[index+1][newSum + 1000]                   │
│                                                            │
│ TRANSITION:                                                │
│ dp[index][currentSum + 1000] = add + subtract              │
│                                                            │
│ Add both because every valid combination must choose       │
│ either '+' or '-' for the current element.                 │
│                                                            │
│ BOUNDARY CHECK:                                            │
│ Check newSum is within [-1000, +1000] before DP access.    │
│                                                            │
│ FINAL ANSWER:                                              │
│ dp[0][1000]                                                │
│                                                            │
│ Initially, index = 0 and currentSum = 0.                   │
│ So we access dp[0][0 + 1000].                              │
├────────────────────────────────────────────────────────────┤
│ TIME COMPLEXITY:  O(n × 2001)                              │
│ SPACE COMPLEXITY: O(n × 2001)                              │
└────────────────────────────────────────────────────────────┘

*/
