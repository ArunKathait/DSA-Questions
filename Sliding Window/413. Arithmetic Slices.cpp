**********************************************APPROACH 1st(MEMOIZATION)*****************************************************

class Solution {// TC ---> O(N)                        SC ---> O(N)
public:
    int solve(int index, vector<int>& nums, vector<int>& dp)
    {
        // Base case:
        // An arithmetic slice must contain at least 3 elements.
        // Therefore, indices less than 2 cannot form an arithmetic slice.
        if(index < 2)
        {
            return 0;
        }

        // If this index has already been calculated,
        // return the stored result instead of recalculating it.
        if(dp[index] != -1)
        {
            return dp[index];
        }

        // Check whether the last three elements form
        // an arithmetic sequence (equal consecutive differences).
        if(nums[index] - nums[index-1] ==
           nums[index-1] - nums[index-2])
        {
            // Current three elements form one arithmetic slice.
            // We can also extend all arithmetic slices ending at index-1.
            // So, add 1 to the result of the previous index.
            return dp[index] = 1 + solve(index - 1, nums, dp);
        }
        else
        {
            // If the differences are not equal,
            // no arithmetic slice can end at this index.
            return dp[index] = 0;
        }
    }

    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = nums.size();

        // Initialize DP array with -1.
        // -1 means the state has not been calculated yet.
        vector<int> dp(n, -1);

        int ans = 0;

        // Calculate the number of arithmetic slices
        // ending at every index starting from index 2.
        for(int i = 2; i < n; i++)
        {
            // Add the number of arithmetic slices
            // ending at the current index to the total answer.
            ans += solve(i, nums, dp);
        }

        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│           LEETCODE 413: ARITHMETIC SLICES      │
├────────────────────────────────────────────────┤
│ Approach:       Recursion + Memoization        │
│                                                │
│ State:          solve(i) = Number of arithmetic│
│                 slices ending at index i       │
│                                                │
│ Base Case:      i < 2 → return 0               │
│                                                │
│ Condition:      nums[i]-nums[i-1] ==           │
│                 nums[i-1]-nums[i-2]            │
│                                                │
│ Transition:     dp[i] = 1 + solve(i-1)         │
│ Otherwise:      dp[i] = 0                      │
│                                                │
│ Memoization:    Store result in dp[i]          │
│ Final Answer:   Sum of solve(i), i = 2 to n-1  │
│                                                │
│ Time:           O(n)                           │
│ Space:          O(n) DP + O(n) recursion stack │
└────────────────────────────────────────────────┘

*/

**********************************************APPROACH 2nd(TABULATION)****************************************************

class Solution {// TC ---> O(N)                                 SC ---> O(N)
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = nums.size();

        // dp[i] represents the number of arithmetic slices
        // ending at index i.
        // Initialize with 0 because at least 3 elements
        // are required to form an arithmetic slice.
        vector<int> dp(n, 0);

        int ans = 0;

        // Start from index 2 because we need at least
        // 3 consecutive elements to check an arithmetic sequence.
        for(int i = 2; i < n; i++)
        {
            // Check whether the differences between
            // consecutive elements are equal.
            if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2])
            {
                // The current three elements form an arithmetic slice.
                // Also, we can extend all arithmetic slices
                // ending at index i-1 by including nums[i].
                // Therefore, add 1 to the previous DP result.
                dp[i] = 1 + dp[i-1];
            }
            else
            {
                // If differences are not equal,
                // no arithmetic slice can end at index i.
                dp[i] = 0;
            }

            // Add the number of arithmetic slices ending
            // at the current index to the total answer.
            ans += dp[i];
        }

        // Return the total number of arithmetic slices.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│       LEETCODE 413 - ARITHMETIC SLICES         │
├────────────────────────────────────────────────┤
│ Approach:       Dynamic Programming            │
│                 (Bottom-Up / Tabulation)       │
│                                                │
│ State:          dp[i] = Number of arithmetic   │
│                 slices ending at index i       │
│                                                │
│ Base Case:      dp[0] = dp[1] = 0              │
│                                                │
│ Condition:      nums[i]-nums[i-1] ==           │
│                 nums[i-1]-nums[i-2]            │
│                                                │
│ Transition:     dp[i] = 1 + dp[i-1]            │
│ Otherwise:      dp[i] = 0                      │
│                                                │
│ Final Answer:   ans += dp[i]                   │
│                                                │
│ Time:           O(n)                           │
│ Space:          O(n)                           │
└────────────────────────────────────────────────┘

*/

******************************************APPROACH 3rd(SLIDING WINDOW)***************************************************

class Solution {// TC ---> O(N)                                SC ---> O(1)
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
       int n = nums.size();

       // Stores the total number of arithmetic slices.
       int ans = 0;

       // Stores the number of arithmetic slices
       // ending at the current index.
       int count = 0;

       // Start from index 2 because at least 3 elements
       // are required to form an arithmetic slice.
       for(int i = 2; i < n; i++)
       {
         // Check whether the differences between
         // consecutive elements are equal.
         if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2])
         {
            // We found one new arithmetic slice
            // consisting of the current three elements.
            count++;

            // Add all arithmetic slices ending at the
            // current index to the total answer.
            // This also includes longer slices formed
            // by extending previously existing slices.
            ans += count;
         }
         else
         {
            // The arithmetic sequence is broken.
            // Reset count because no previous arithmetic
            // slice can be extended through this index.
            count = 0;
         }
       }

       // Return the total number of arithmetic slices.
       return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│       LEETCODE 413 - ARITHMETIC SLICES         │
├────────────────────────────────────────────────┤
│ Approach:       Space Optimized DP             │
│                                                │
│ State:          count = Arithmetic slices      │
│                 ending at current index        │
│                                                │
│ Condition:      nums[i]-nums[i-1] ==           │
│                 nums[i-1]-nums[i-2]            │
│                                                │
│ If TRUE:        count++                        │
│                 ans += count                   │
│                                                │
│ If FALSE:       count = 0                      │
│                                                │
│ Key Idea:       Extend previous arithmetic     │
│                 slices to form longer slices.  │
│                                                │
│ Time:           O(n)                           │
│ Space:          O(1)                           │
└────────────────────────────────────────────────┘

*/
