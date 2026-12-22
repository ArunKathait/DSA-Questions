**************************************************APPROACH 1st(MEMOIZATION)*************************************************

class Solution {// TIME  : O(n × k)                        SPACE : O(n × k)
public:

    int solve(int index, int n, vector<int>& nums, int k,vector<vector<int>>& dp) 
    {
        // Base Case 1:
        // We have successfully robbed exactly k houses.
        // No more houses need to be robbed.
        // Return 0 because no additional capability is required.
        if (k == 0) 
        {
            return 0;
        }

        // Base Case 2:
        // We have reached the end of the array
        // but still need to rob more houses.
        // This is an invalid possibility.
        //
        // k < 0 means we have already exceeded
        // the required number of houses.
        if (index >= n || k < 0) 
        {
            return INT_MAX;
        }

        // Step 1: Check whether this state is already calculated.
        // dp[index][k] represents the minimum capability
        // required starting from index while robbing k houses.
        if (dp[index][k] != -1) 
        {
            return dp[index][k];
        }

        // Step 2: TAKE the current house.
        //
        // If we rob the current house:
        // 1. Its value is nums[index].
        // 2. We cannot rob the adjacent house.
        // 3. Therefore, move to index + 2.
        // 4. We need to rob k - 1 more houses.
        //
        // Capability is the maximum value among
        // all houses that we rob.
        int take = max(nums[index],solve(index + 2, n, nums, k - 1, dp));

        // Step 3: NOT TAKE the current house.
        //
        // Skip the current house.
        // Move to the next index.
        // Still need to rob k houses.
        int notTake = solve(index + 1, n, nums, k, dp);

        // Step 4: Choose the minimum capability
        // between taking and not taking the current house.
        return dp[index][k] = min(take, notTake);
    }

    int minCapability(vector<int>& nums, int k) {

        int n = nums.size();

        // dp[index][k]:
        // Minimum possible maximum robbed value
        // starting from index and selecting k houses.
        //
        // Initially, -1 means the state is not calculated.
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, -1));

        // Start from index 0 and select k houses.
        return solve(0, n, nums, k, dp);
    }
};

/*

┌────────────────────────────────────────────────────┐
│                 HOUSE ROBBER IV                    │
├────────────────────────────────────────────────────┤
│ APPROACH: Recursion + Memoization (Top-Down DP)    │
├────────────────────────────────────────────────────┤
│ PROBLEM:                                           │
│ Rob exactly K non-adjacent houses while minimizing │
│ the maximum money robbed from any single house.    │
├────────────────────────────────────────────────────┤
│ DP STATE:                                          │
│ dp[index][k] = Minimum capability required         │
│                from index, selecting k houses.     │
├────────────────────────────────────────────────────┤
│ TWO CHOICES:                                       │
│                                                    │
│ 1. TAKE:                                           │
│    max(nums[index], solve(index+2, k-1))           │
│    • Rob current house.                            │
│    • Skip adjacent house.                          │
│    • Decrease remaining k by 1.                    │
│                                                    │
│ 2. NOT TAKE:                                       │
│    solve(index+1, k)                               │
│    • Skip current house.                           │
│    • Move to next index.                           │
│    • Remaining k stays unchanged.                  │
├────────────────────────────────────────────────────┤
│ DP TRANSITION:                                     │
│ dp[index][k] = min(take, notTake)                  │
│                                                    │
│ WHY max()?                                         │
│ Capability is the maximum value of robbed houses.  │
│                                                    │
│ WHY min()?                                         │
│ We want the minimum possible capability.           │
├────────────────────────────────────────────────────┤
│ BASE CASES:                                        │
│ k == 0       → return 0 (selection completed)      │
│ index >= n   → return INT_MAX (invalid selection)  │
├────────────────────────────────────────────────────┤
│ EXAMPLE:                                           │
│ nums = [2, 3, 5, 9], k = 2                         │
│ Rob [2, 5] → max(2, 5) = 5                         │
│ Answer = 5                                         │
├────────────────────────────────────────────────────┤
│ TIME  : O(n × k)                                   │
│ SPACE : O(n × k) + O(n) recursion stack            │
├────────────────────────────────────────────────────┤
│ KEY IDEA:                                          │
│ TAKE → index + 2, k - 1                            │
│ SKIP → index + 1, k                                │
│ Minimize the maximum value among selected houses.  │
└────────────────────────────────────────────────────┘

*/

**********************************************APPROACH 2nd(BINARY SEARCH)*************************************************

class Solution {// TIME  : O(n log M)                           SPACE : O(1) 
public:
    // Function to check whether we can rob at least k houses
    // without robbing adjacent houses, using capability = mid.
    int isPossible(int mid, vector<int>& nums, int k) {

        // Count the number of houses we can rob.
        int house = 0;

        for (int i = 0; i < nums.size(); i++) 
        {
            // If the current house value is <= mid,
            // we are allowed to rob this house.
            if (nums[i] <= mid) 
            {
                // Rob the current house.
                house++;

                // Skip the next house because
                // we cannot rob two adjacent houses.
                //
                // The for loop will increment i again,
                // so this effectively skips index i + 1.
                i++;
            }
        }

        // Check whether we can rob at least k houses.
        // If yes, the current capability is possible.
        return house >= k;
    }

    int minCapability(vector<int>& nums, int k) {

        int n = nums.size();

        // Minimum possible capability:
        // We cannot have capability smaller than
        // the minimum house value.
        int low = *min_element(nums.begin(), nums.end());

        // Maximum possible capability:
        // At this capability, every house is eligible.
        int high = *max_element(nums.begin(), nums.end());

        // Store the best possible answer found so far.
        int ans = high;

        // Binary Search on the capability.
        while (low <= high) 
        {
            // Calculate the middle capability.
            int mid = low + (high - low) / 2;

            // Check whether we can rob at least k houses
            // with maximum allowed capability = mid.
            if (isPossible(mid, nums, k)) 
            {
                // Current capability is valid.
                // Store it as a potential answer.
                ans = mid;

                // Try to find an even smaller capability.
                high = mid - 1;
            }
            else 
            {
                // Current capability is insufficient.
                // Increase the capability to allow
                // more houses to be robbed.
                low = mid + 1;
            }
        }

        // Return the minimum valid capability.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────────┐
│                  HOUSE ROBBER IV                       │
│                   LEETCODE 2560                        │
├────────────────────────────────────────────────────────┤
│ APPROACH: Binary Search on Answer + Greedy             │
├────────────────────────────────────────────────────────┤
│ PROBLEM:                                               │
│ Rob at least K non-adjacent houses while minimizing    │
│ the maximum money robbed from any single house.        │
├────────────────────────────────────────────────────────┤
│ 1. SEARCH SPACE                                        │
│    low  = Minimum element in nums                      │
│    high = Maximum element in nums                      │
│                                                        │
│    mid = low + (high - low) / 2                        │
│    mid represents the maximum allowed capability.      │
│    mid need not be present in the array.               │
├────────────────────────────────────────────────────────┤
│ 2. GREEDY FEASIBILITY CHECK: isPossible(mid)           │
│                                                        │
│    • Traverse the array from left to right.            │
│    • If nums[i] <= mid:                                │
│        - Rob the current house.                        │
│        - Increment house count.                        │
│        - Skip the adjacent house using i++.            │
│    • Otherwise, skip the current house.                │
│                                                        │
│    Return house >= k.                                  │
│                                                        │
│    WHY GREEDY?                                         │
│    Rob the earliest eligible house to leave            │
│    maximum remaining houses available.                 │
├────────────────────────────────────────────────────────┤
│ 3. BINARY SEARCH DECISIONS                             │
│                                                        │
│    IF isPossible(mid) == true:                         │
│       • At least K houses can be robbed.               │
│       • Store ans = mid.                               │
│       • Search for smaller capability.                 │
│       • high = mid - 1                                 │
│                                                        │
│    IF isPossible(mid) == false:                        │
│       • Cannot rob K houses.                           │
│       • Need a larger capability.                      │
│       • low = mid + 1                                  │
├────────────────────────────────────────────────────────┤
│ 4. DRY RUN                                             │
│                                                        │
│    nums = [2, 3, 5, 9], k = 2                          │
│                                                        │
│    low = 2, high = 9                                   │
│                                                        │
│    mid = 5 → Rob [2, 5] → Possible                     │
│              ans = 5, high = 4                         │
│                                                        │
│    mid = 3 → Rob [2] → Not Possible                    │
│              low = 4                                   │
│                                                        │
│    mid = 4 → Rob [2] → Not Possible                    │
│              low = 5                                   │
│                                                        │
│    low > high → Stop                                   │
│    Answer = 5                                          │
├────────────────────────────────────────────────────────┤
│ 5. IMPORTANT OBSERVATIONS                              │
│                                                        │
│    • Capability = Maximum value among robbed houses.   │
│    • No two adjacent houses can be robbed.             │
│    • mid is a limit, not necessarily an array element. │
│    • Possible → Search Left for a smaller answer.      │
│    • Not Possible → Search Right for a larger answer.  │
│    • Final answer is an element of nums.               │
├────────────────────────────────────────────────────────┤
│ COMPLEXITY                                             │
│                                                        │
│    n = Number of houses                                │
│    M = Maximum value in nums                           │
│                                                        │
│    Time  : O(n × log M)                                │
│    Space : O(1)                                        │
├────────────────────────────────────────────────────────┤
│ KEY PATTERN:                                           │
│ MINIMIZE THE MAXIMUM → BINARY SEARCH ON ANSWER         │
│ Check feasibility using GREEDY.                        │
└────────────────────────────────────────────────────────┘

*/
