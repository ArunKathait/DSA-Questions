***************************************************APPROACH 1st(MEMOIZATION)*************************************************

class Solution {// Time  : O(n × target)                       Space : O(target)
public:
    int solve(int index, int n, vector<int>& nums, int target, vector<vector<int>>& dp)
    {
        // If target becomes 0, we have found one valid sequence.
        if(target == 0)
        {
            return 1;
        }

        // If we have checked all elements or target becomes negative,
        // this path cannot form a valid sequence.
        if(index >= n || target < 0)
        {
            return 0;
        }

        // If this state has already been calculated,
        // return the stored answer instead of calculating again.
        if(dp[index][target] != -1)
        {
            return dp[index][target];
        }

        // TAKE:
        // Select nums[index] and subtract it from target.
        //
        // Call solve(0, ...) because we can use any number again,
        // including numbers that appeared before the current index.
        // This also allows different orders to be counted.
        int take = solve(0, n, nums, target - nums[index], dp);

        // NOT TAKE:
        // Skip the current element and move to the next index.
        int notTake = solve(index + 1, n, nums, target, dp);

        // Store and return the total number of valid sequences
        // obtained by taking or skipping the current element.
        return dp[index][target] = take + notTake;
    }

    int combinationSum4(vector<int>& nums, int target) {
        int n = nums.size();

        // dp[index][target]:
        // Stores the number of ways to make 'target'
        // starting from the current index.
        //
        // -1 means this state has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, -1));

        // Start from index 0 with the original target.
        return solve(0, n, nums, target, dp);
    }
};

/*

┌────────────────────────────────────────────────────────┐
│           Combination Sum IV (LeetCode 377)            │
├────────────────────────────────────────────────────────┤
│ Approach: Recursion + Memoization (DP)                 │
│                                                        │
│ Goal: Count the number of ordered sequences whose      │
│       sum equals target.                               │
│                                                        │
│ KEY IDEA:                                              │
│ 1. TAKE: Select the current number and subtract it     │
│    from target.                                        │
│ 2. NOT TAKE: Skip the current number (index + 1).      │
│ 3. After TAKE, restart from index 0 because numbers    │
│    can be reused.                                      │
│ 4. Order matters: 1+2 and 2+1 are different sequences. │
│                                                        │
│ BASE CASES:                                            │
│ target == 0 → Return 1 (one valid sequence found).     │
│ target < 0  → Return 0 (invalid sequence).             │
│ index == n  → Return 0 (no numbers left to try).       │
│                                                        │
│ EXAMPLE: nums = [1,2,3], target = 4                    │
│                                                        │
│ 1+1+1+1                                                │
│ 1+1+2, 1+2+1, 2+1+1                                    │
│ 1+3, 3+1                                               │
│ 2+2                                                    │
│                                                        │
│ Total ordered sequences = 7                            │
├────────────────────────────────────────────────────────┤
│ TIME & SPACE COMPLEXITY                                │
│                                                        │
│ Correct memoized approach (dp[target]):                │
│ Time  : O(n × target)                                  │
│         Each target state is calculated once, and      │
│         each state tries all n numbers.                │
│                                                        │
│ Space : O(target)                                      │
│         DP array + recursion stack.                    │
│                                                        │
│ IMPORTANT NOTE:                                        │
│ The index-based dp[index][target] in the code above    │
│ is not a correct memoization state for counting all    │
│ ordered sequences. Use dp[target] instead.             │
└────────────────────────────────────────────────────────┘

*/

************************************************APPROACH 1st(TABULATION)*************************************************

class Solution {// TIME COMPLEXITY: O(n × target)               SPACE COMPLEXITY: O(target)
public:
    int combinationSum4(vector<int>& nums, int target) {
        int n = nums.size();

        // dp[i] represents the number of ordered sequences
        // whose sum is equal to i.
        vector<unsigned int> dp(target + 1, 0);

        // Base case:
        // There is exactly 1 way to make sum 0:
        // by selecting no element.
        dp[0] = 1;

        // Calculate the number of ways for every sum
        // starting from 1 up to target.
        for(int currentTarget = 1; currentTarget <= target; currentTarget++)
        {
            // Try every number as the LAST selected element.
            for(int i = 0; i < n; i++)
            {
                // We can select nums[i] only if it does not
                // exceed the current target.
                if(currentTarget >= nums[i])
                {
                    // TAKE:
                    // If we select nums[i], we need to form
                    // the remaining sum:
                    // currentTarget - nums[i].
                    //
                    // dp[currentTarget - nums[i]] stores
                    // the number of ways to form that remaining sum.
                    int take = dp[currentTarget - nums[i]];

                    // Add those ways to the current target.
                    //
                    // Different numbers can be selected last,
                    // so we add the ways obtained from each choice.
                    dp[currentTarget] += take;
                }
            }
        }

        // Return the number of ordered sequences
        // that form the required target.
        return dp[target];
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       Combination Sum IV (LeetCode 377)              │
├──────────────────────────────────────────────────────┤
│ Approach: 1D DP – Tabulation (Bottom-Up)             │
│                                                      │
│ Goal: Count ordered sequences whose sum = target.    │
│                                                      │
│ DP STATE:                                            │
│ dp[i] = Number of ordered ways to form sum i.        │
│                                                      │
│ BASE CASE:                                           │
│ dp[0] = 1                                            │
│ One way to make sum 0: select nothing.               │
│                                                      │
│ TRANSITION:                                          │
│ If currentTarget >= nums[i]:                         │
│                                                      │
│ dp[currentTarget] +=                                 │
│     dp[currentTarget - nums[i]]                      │
│                                                      │
│ EXPLANATION:                                         │
│ 1. Consider every possible target from 1 to target.  │
│ 2. Try every number as the LAST selected element.    │
│ 3. Subtract that number from currentTarget.          │
│ 4. Add the ways to form the remaining target.        │
│                                                      │
│ LOOP ORDER:                                          │
│ Outer loop  → currentTarget                          │
│ Inner loop  → nums                                   │
│                                                      │
│ WHY THIS ORDER?                                      │
│ Order matters, so 1+2 and 2+1 are counted separately.│
│                                                      │
│ EXAMPLE: nums = [1,2,3], target = 4                  │
│ dp = [1, 1, 2, 4, 7]                                 │
│                                                      │
│ Valid sequences = 7                                  │
│                                                      │
│ TIME COMPLEXITY:                                     │
│ O(n × target)                                        │
│ Each target checks all n available numbers.          │
│                                                      │
│ SPACE COMPLEXITY:                                    │
│ O(target)                                            │
│ Only a 1D DP array of size target + 1 is used.       │
└──────────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(MEMOIZATION)**********************************************

class Solution {// TIME COMPLEXITY: O(n × target)            SPACE COMPLEXITY: O(target)
public:
    int solve(vector<int>& nums, int target, vector<int>& dp)
    {
        // Base case:
        // If target becomes 0, we have found one valid sequence.
        if(target == 0)
        {
            return 1;
        }

        // If target becomes negative, this sequence is invalid.
        if(target < 0)
        {
            return 0;
        }

        // If this target has already been calculated,
        // return its stored result instead of solving again.
        if(dp[target] != -1)
        {
            return dp[target];
        }

        // Stores the total number of valid sequences
        // that can form the current target.
        int count = 0;

        // Try every number from nums as the next selected number.
        for(auto &num : nums)
        {
            // TAKE:
            // Select num and reduce the remaining target.
            //
            // We can start from any number again because
            // elements can be reused and order matters.
            count += solve(nums, target - num, dp);
        }

        // Store the calculated answer for this target
        // and return it.
        return dp[target] = count;
    }

    int combinationSum4(vector<int>& nums, int target) {
        int n = nums.size();

        // dp[i] stores the number of ordered sequences
        // that can form sum i.
        //
        // -1 means this target has not been calculated yet.
        vector<int> dp(target + 1, -1);

        // Start recursion with the original target.
        return solve(nums, target, dp);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       Combination Sum IV (LeetCode 377)              │
├──────────────────────────────────────────────────────┤
│ Approach: Recursion + Memoization (Top-Down DP)      │
│                                                      │
│ GOAL:                                                │
│ Count ordered sequences whose sum equals target.     │
│                                                      │
│ DP STATE:                                            │
│ dp[target] = Number of ordered ways to form target.  │
│                                                      │
│ BASE CASES:                                          │
│ target == 0 → Return 1 (valid sequence found).       │
│ target < 0  → Return 0 (invalid sequence).           │
│                                                      │
│ TRANSITION:                                          │
│ count = 0                                            │
│ For every num in nums:                               │
│     count += solve(nums, target - num, dp)           │
│                                                      │
│ KEY IDEA:                                            │
│ 1. Try every number at each recursive call.          │
│ 2. Select a number and reduce the remaining target.  │
│ 3. Numbers can be reused, so every call starts with  │
│    all available numbers again.                      │
│ 4. Different orders count as different sequences.    │
│ 5. Store the result in dp[target] to avoid           │
│    recalculating the same target.                    │
│                                                      │
│ EXAMPLE: nums = [1,2,3], target = 4                  │
│                                                      │
│ Valid sequences = 7                                  │
│ 1+1+1+1, 1+1+2, 1+2+1, 2+1+1                         │
│ 1+3, 3+1, 2+2                                        │
├──────────────────────────────────────────────────────┤
│ TIME COMPLEXITY:                                     │
│ O(n × target)                                        │
│ Each target is calculated once; each call tries      │
│ all n available numbers.                             │
│                                                      │
│ SPACE COMPLEXITY:                                    │
│ O(target)                                            │
│ DP array + recursion stack.                          │
└──────────────────────────────────────────────────────┘

*/

******************************************APPROACH 2nd(TABULATION)****************************************************

class Solution {
public:
    int combinationSum4(vector<int>& nums, int target) {
        int n = nums.size();

        // dp[i] = Number of ordered ways to form sum i.
        vector<int> dp(target + 1, 0);

        // Base case: One way to form sum 0 (select nothing).
        dp[0] = 1;

        // Calculate answers from smaller targets to larger targets.
        for(int currentTarget = 1; currentTarget <= target; currentTarget++)
        {
            // Try every available number.
            for(int i = 0; i < n; i++)
            {
                // Select nums[i] only if it does not exceed currentTarget.
                if(currentTarget >= nums[i])
                {
                    // TAKE: Add the ways to form the remaining target.
                    dp[currentTarget] += dp[currentTarget - nums[i]];
                }
            }
        }

        return dp[target];
    }
};
