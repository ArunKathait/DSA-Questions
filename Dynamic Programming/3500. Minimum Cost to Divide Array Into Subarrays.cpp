***************************************************APPROACH 1st(MEMOIZATION)**********************************************

class Solution {// Time: O(n²)                             DP Space: O(n)
public:
    typedef long long ll;

    // dp[l] stores the minimum cost required to divide
    // the array starting from index l to the end.
    ll dp[1001];

    ll solve(int l, int n, vector<ll>& prefixNums,
             vector<ll>& prefixCost, int k)
    {
        // Base case:
        // If l == n, all elements have been divided into subarrays.
        // No additional cost is required.
        if(l == n)
        {
            return 0;
        }

        // If we have already calculated the answer for index l,
        // return the stored result instead of recalculating it.
        if(dp[l] != -1)
        {
            return dp[l];
        }

        // Store the minimum cost among all possible partitions.
        ll best = LLONG_MAX;

        // Sum of cost elements before the current starting index l.
        // If l == 0, there are no elements before l.
        ll costBeforeStart = (l > 0) ? prefixCost[l - 1] : 0;

        // Sum of cost elements from index l to the last index.
        // This represents the remaining cost sum.
        ll remainingCostSum = prefixCost[n - 1] - costBeforeStart;

        // Try every possible ending index r for the current subarray.
        // So, we are considering subarrays:
        // [l...l], [l...l+1], [l...l+2], ... [l...n-1]
        for(int r = l; r < n; r++)
        {
            // Sum of cost elements in the current subarray [l...r].
            // Prefix sum gives this in O(1) time.
            ll subArrayCostSum = prefixCost[r] - costBeforeStart;

            // Calculate the cost of choosing [l...r] as the current subarray.
            //
            // prefixNums[r]:
            // Sum of nums from index 0 to r.
            //
            // subArrayCostSum:
            // Sum of cost from index l to r.
            //
            // k * remainingCostSum:
            // Additional k contribution for the remaining cost elements.
            ll currentSubArrayCost =
                (prefixNums[r] * subArrayCostSum)
                + (1LL * k * remainingCostSum);

            // After choosing [l...r], the next subarray must start at r+1.
            // Recursively calculate the minimum cost for the remaining elements.
            //
            // Add the current subarray cost to the future cost
            // and update the minimum answer.
            best = min(best,
                       currentSubArrayCost +
                       solve(r + 1, n, prefixNums, prefixCost, k));
        }

        // Store the calculated answer for index l.
        return dp[l] = best;
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k)
    {
        int n = nums.size();

        // Initially, no DP state has been calculated.
        memset(dp, -1, sizeof(dp));

        // Prefix sum arrays:
        // prefixNums[i] = nums[0] + nums[1] + ... + nums[i]
        // prefixCost[i] = cost[0] + cost[1] + ... + cost[i]
        vector<ll> prefixNums(n);
        vector<ll> prefixCost(n);

        // Initialize prefix sums for the first element.
        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];

        // Build prefix sums for the remaining elements.
        for(int i = 1; i < n; i++)
        {
            prefixNums[i] = prefixNums[i - 1] + nums[i];
            prefixCost[i] = prefixCost[i - 1] + cost[i];
        }

        // Start dividing the array from index 0.
        return solve(0, n, prefixNums, prefixCost, k);
    }
};

/*

┌────────────────────────────────────────────────────────┐
│  LEETCODE 3500 – MINIMUM COST TO DIVIDE ARRAY          │
├────────────────────────────────────────────────────────┤
│ Approach: Top-Down DP (Memoization) + Prefix Sum       │
│                                                        │
│ DP State:                                              │
│ dp[l] = Minimum cost to divide the array from index l  │
│         to the end.                                    │
│                                                        │
│ Base Case:                                             │
│ l == n → return 0                                      │
│                                                        │
│ Prefix Sum:                                            │
│ prefixNums[r] = Sum of nums[0 ... r]                   │
│ prefixCost[r] = Sum of cost[0 ... r]                   │
│                                                        │
│ Variables:                                             │
│ costBeforeStart = Sum of cost before index l           │
│ remainingCostSum = Sum of cost from l to n-1           │
│ subArrayCostSum = Sum of cost from l to r              │
│                                                        │
│ Choice:                                                │
│ Try every possible subarray [l ... r].                 │
│                                                        │
│ Current Subarray Cost:                                 │
│ prefixNums[r] * subArrayCostSum                        │
│              + k * remainingCostSum                    │
│                                                        │
│ Recurrence:                                            │
│ dp[l] = min(currentSubArrayCost + solve(r+1))          │
│                                                        │
│ Final Answer: solve(0)                                 │
│                                                        │
├────────────────────────────────────────────────────────┤
│ Time Complexity:       O(n²)                           │
│ DP Space:              O(n)                            │
│ Recursion Stack:       O(n)                            │
└────────────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(TABULATION)*************************************************

class Solution {// Time Complexity:  O(n²)                    DP Space: O(n)
public:
    typedef long long ll;

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k)
    {
        int n = nums.size();

        // ------------------------------------------------
        // STEP 1: BUILD PREFIX SUM ARRAYS
        // ------------------------------------------------

        // prefixNums[i] stores the sum of nums from index 0 to i.
        // prefixCost[i] stores the sum of cost from index 0 to i.
        //
        // This helps us calculate any subarray sum in O(1).

        vector<ll> prefixNums(n);
        vector<ll> prefixCost(n);

        // Initialize prefix sums for the first element.
        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];

        // Build prefix sums for the remaining elements.
        for(int i = 1; i < n; i++)
        {
            prefixNums[i] = prefixNums[i - 1] + nums[i];
            prefixCost[i] = prefixCost[i - 1] + cost[i];
        }

        // ------------------------------------------------
        // STEP 2: INITIALIZE DP ARRAY
        // ------------------------------------------------

        // dp[l] represents the minimum cost required to
        // divide the array starting from index l to n-1.
        //
        // We initialize every state with LLONG_MAX because
        // we want to find the minimum possible cost.

        vector<ll> dp(n + 1, LLONG_MAX);

        // Base case:
        // If no elements are remaining, no additional cost is needed.
        //
        // This is equivalent to solve(n) = 0 in memoization.
        dp[n] = 0;

        // ------------------------------------------------
        // STEP 3: FILL DP FROM RIGHT TO LEFT
        // ------------------------------------------------

        // We iterate backwards because dp[l] depends on dp[r+1].
        // So, the states to the right must be calculated first.

        for(int l = n - 1; l >= 0; l--)
        {
            // Stores the minimum cost for the current starting index l.
            ll best = LLONG_MAX;

            // Calculate the sum of cost elements before index l.
            //
            // Example:
            // If l = 2, costBeforeStart = prefixCost[1].
            //
            // If l = 0, there are no elements before l, so it is 0.

            ll costBeforeStart = (l > 0) ? prefixCost[l - 1] : 0;

            // Calculate the sum of cost elements from index l to n-1.
            //
            // This is the remaining cost sum used in the
            // additional k contribution.

            ll remainingCostSum = prefixCost[n - 1] - costBeforeStart;

            // ------------------------------------------------
            // STEP 4: TRY ALL POSSIBLE ENDING INDICES
            // ------------------------------------------------

            // We try every possible subarray starting at l:
            //
            // [l...l]
            // [l...l+1]
            // [l...l+2]
            // ...
            // [l...n-1]

            for(int r = l; r < n; r++)
            {
                // Calculate the sum of cost elements in [l...r].
                //
                // Prefix sum formula:
                // Sum(l...r) = prefixCost[r] - prefixCost[l-1]
                //
                // Here, costBeforeStart represents prefixCost[l-1].

                ll subArrayCostSum = prefixCost[r] - costBeforeStart;

                // Calculate the cost of selecting [l...r].
                //
                // prefixNums[r]:
                // Sum of nums from index 0 to r.
                //
                // subArrayCostSum:
                // Sum of cost from index l to r.
                //
                // k * remainingCostSum:
                // Additional k contribution for the remaining
                // cost elements.

                ll currentSubArrayCost = (prefixNums[r] * subArrayCostSum) + (1LL * k * remainingCostSum);

                // ------------------------------------------------
                // STEP 5: DP TRANSITION
                // ------------------------------------------------

                // We have selected the current subarray [l...r].
                //
                // The next subarray must start from r+1.
                //
                // dp[r+1] already contains the minimum cost
                // required to divide the remaining elements.
                //
                // Add current subarray cost + remaining DP cost
                // and update the minimum answer.

                best = min(best,currentSubArrayCost + dp[r + 1]);
            }

            // Store the minimum cost for starting index l.
            dp[l] = best;
        }

        // dp[0] represents the minimum cost to divide
        // the complete array starting from index 0.
        return dp[0];
    }
};

/*

┌──────────────────────────────────────────────────────┐
│  LEETCODE 3500 – MINIMUM COST TO DIVIDE ARRAY        │
├──────────────────────────────────────────────────────┤
│ Approach: Bottom-Up DP + Prefix Sum                  │
│                                                      │
│ DP State:                                            │
│ dp[l] = Minimum cost to divide elements from l       │
│         to n-1.                                      │
│                                                      │
│ Base Case:                                           │
│ dp[n] = 0  (No elements left to divide)              │
│                                                      │
│ Prefix Sum:                                          │
│ prefixNums[r] = Sum of nums[0...r]                   │
│ prefixCost[r] = Sum of cost[0...r]                   │
│                                                      │
│ Variables:                                           │
│ costBeforeStart = Cost before index l                │
│ remainingCostSum = Cost from l to n-1                │
│ subArrayCostSum = Cost from l to r                   │
│                                                      │
│ Choices:                                             │
│ Try every possible subarray [l...r].                 │
│                                                      │
│ Current Subarray Cost:                               │
│ prefixNums[r] * subArrayCostSum                      │
│              + k * remainingCostSum                  │
│                                                      │
│ DP Transition:                                       │
│ dp[l] = min(currentCost + dp[r+1])                   │
│                                                      │
│ Iteration:                                           │
│ l = n-1 to 0                                         │
│ r = l to n-1                                         │
│                                                      │
│ Final Answer: dp[0]                                  │
├──────────────────────────────────────────────────────┤
│ Time Complexity:  O(n²)                              │
│ DP Space:         O(n)                               │
│ Recursion Stack:  O(1)                               │
└──────────────────────────────────────────────────────┘

*/
