**********************************************APPROACH 1st(MEMOIZATION)***************************************************

class Solution {// Time  : O(n²)                               Space : O(n²) DP + O(n) recursion stack
public:
    int solve(int index, int n, int prev, vector<vector<int>>& envelopes, vector<vector<int>>& dp)
    {
        // Base case:
        // All envelopes have been processed.
        if(index >= n)
        {
            return 0;
        }

        // Check if this state is already calculated.
        // prev + 1 is used because prev can be -1.
        // When prev = -1, we access column 0.
        if(dp[index][prev + 1] != -1)
        {
            return dp[index][prev + 1];
        }

        int take = 0;

        // Choice 1: Take the current envelope.
        //
        // If prev = -1, no previous envelope exists,
        // so we can directly select the current envelope.
        //
        // Otherwise, both width and height of the current
        // envelope must be greater than the previous envelope.
        if(prev == -1 ||
           (envelopes[index][0] > envelopes[prev][0] &&
            envelopes[index][1] > envelopes[prev][1]))
        {
            // Select current envelope (+1)
            // Update prev to current index.
            take = 1 + solve(index + 1, n, index, envelopes, dp);
        }

        // Choice 2: Do not take the current envelope.
        // Move to the next envelope without changing prev.
        int notTake = solve(index + 1, n, prev, envelopes, dp);

        // Store and return the maximum result of both choices.
        return dp[index][prev + 1] = max(take, notTake);
    }

    int maxEnvelopes(vector<vector<int>>& envelopes)
    {
        int n = envelopes.size();

        // Sort envelopes by width and then height in ascending order.
        sort(envelopes.begin(), envelopes.end());

        // dp[index][prev + 1]
        // Rows represent current envelope index.
        // Columns represent previous envelope index.
        // n + 1 columns handle prev = -1 to n-1.
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));

        // Initially:
        // index = 0 (first envelope)
        // prev = -1 (no previous envelope selected)
        return solve(0, n, -1, envelopes, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       LEETCODE 354 – RUSSIAN DOLL ENVELOPES              │
├──────────────────────────────────────────────────────────┤
│ PATTERN: LIS + TAKE / NOT TAKE DP (MEMOIZATION)          │
├──────────────────────────────────────────────────────────┤
│ DP STATE:                                                │
│ solve(index, prev)                                       │
│                                                          │
│ index = Current envelope being considered.               │
│ prev  = Index of previously selected envelope.           │
│ prev = -1 means no envelope selected yet.                │
├──────────────────────────────────────────────────────────┤
│ BASE CASE:                                               │
│ if(index >= n) return 0;                                 │
│ All envelopes have been processed.                       │
├──────────────────────────────────────────────────────────┤
│ CHOICE 1: TAKE                                           │
│                                                          │
│ Condition:                                               │
│ prev == -1 OR                                            │
│ current width > previous width AND                       │
│ current height > previous height.                        │
│                                                          │
│ take = 1 + solve(index + 1, index);                      │
│                                                          │
│ +1 because we select the current envelope.               │
│ prev becomes index because current is now selected.      │
├──────────────────────────────────────────────────────────┤
│ CHOICE 2: NOT TAKE                                       │
│                                                          │
│ notTake = solve(index + 1, prev);                        │
│                                                          │
│ Skip current envelope; prev remains unchanged.           │
├──────────────────────────────────────────────────────────┤
│ DP TRANSITION:                                           │
│ dp[index][prev + 1] = max(take, notTake);                │
│                                                          │
│ Why prev + 1?                                            │
│ prev = -1 → DP column 0                                  │
│ prev =  0 → DP column 1                                  │
│ prev =  1 → DP column 2                                  │
│                                                          │
│ Shifting avoids negative array indexing.                 │
├──────────────────────────────────────────────────────────┤
│ INITIALIZATION:                                          │
│ dp[n+1][n+1] = -1                                        │
│ solve(0, n, -1)                                          │
│                                                          │
│ Start from index 0 with no previous envelope.            │
├──────────────────────────────────────────────────────────┤
│ SORTING:                                                 │
│ Width ascending, height ascending (lexicographical).     │
│ Explicitly checking BOTH dimensions ensures correctness. │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│ Time  : O(n²)                                            │
│ Space : O(n²) DP + O(n) recursion stack                  │
├──────────────────────────────────────────────────────────┤
│ KEY IDEA:                                                │
│ Select an envelope only if both dimensions are greater.  │
│ Take updates prev; Not Take keeps prev unchanged.        │
│ Answer = solve(0, n, -1).                                │
└──────────────────────────────────────────────────────────┘

*/

**********************************************APPROACH 2nd(TABULATION)************************************************

class Solution {// TIME:  O(n²)                          SPACE: O(n)
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {

        int n = envelopes.size();

        // Step 1: Sort envelopes in ascending order.
        // First compare width, then height when widths are equal.
        sort(envelopes.begin(), envelopes.end());

        // Stores the maximum number of envelopes
        // that can be nested.
        int maxLIS = 1;

        // dp[i] = Maximum number of envelopes that can be nested
        //          when envelopes[i] is the LAST envelope.
        //
        // Initially, every envelope can form a sequence of length 1
        // because an envelope can always fit inside itself.
        vector<int> dp(n, 1);

        // Step 2: Consider each envelope as the ending envelope.
        for(int i = 0; i < n; i++)
        {
            // Check all previously visited envelopes.
            // Only envelopes before index i can come before it.
            for(int j = 0; j < i; j++)
            {
                // An envelope can fit inside another only if
                // BOTH its width and height are strictly smaller.
                if(envelopes[i][0] > envelopes[j][0] &&
                   envelopes[i][1] > envelopes[j][1])
                {
                    // We can extend the nesting sequence ending at j
                    // by adding the current envelope i.
                    //
                    // dp[j] = best sequence ending at envelope j.
                    // 1 + dp[j] = sequence after adding envelope i.
                    //
                    // Take maximum because multiple previous envelopes
                    // might fit, and we want the longest sequence.
                    dp[i] = max(dp[i], 1 + dp[j]);

                    // Update the overall maximum answer.
                    maxLIS = max(maxLIS, dp[i]);
                }
            }
        }

        // Return the longest valid nesting sequence.
        return maxLIS;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│             RUSSIAN DOLL ENVELOPES – 1D DP               │
├──────────────────────────────────────────────────────────┤
│ PROBLEM:                                                 │
│ Find the maximum number of envelopes that can be nested. │
│ One envelope fits inside another only when BOTH its      │
│ width and height are strictly smaller.                   │
├──────────────────────────────────────────────────────────┤
│ STEP 1: SORT                                             │
│ sort(envelopes.begin(), envelopes.end());                │
│                                                          │
│ Sort by width ascending. If widths are equal, sort       │
│ by height ascending.                                     │
│ This makes sure we only check previous envelopes.        │
├──────────────────────────────────────────────────────────┤
│ STEP 2: DP STATE                                         │
│ dp[i] = Maximum number of envelopes that can be nested   │
│         when envelope i is the LAST envelope.            │
│                                                          │
│ Example: dp[i] = 3 means the longest valid sequence      │
│ ending at envelope i contains 3 envelopes.               │
├──────────────────────────────────────────────────────────┤
│ STEP 3: BASE CASE                                        │
│ dp[i] = 1                                                │
│                                                          │
│ Every envelope can form a sequence of length 1 by        │
│ itself, even if no other envelope fits inside it.        │
├──────────────────────────────────────────────────────────┤
│ STEP 4: TRANSITION                                       │
│ Check every previous envelope j, where j < i.            │
│                                                          │
│ CONDITION:                                               │
│ width[i] > width[j] AND height[i] > height[j]            │
│                                                          │
│ If both are true, envelope j can fit inside envelope i.  │
│                                                          │
│ dp[i] = max(dp[i], 1 + dp[j])                            │
│                                                          │
│ WHY 1 + dp[j]?                                           │
│ dp[j] gives the best sequence ending at j.               │
│ Add envelope i to that sequence, so length increases     │
│ by 1. Take max because multiple previous envelopes       │
│ might fit, and we need the longest sequence.             │
├──────────────────────────────────────────────────────────┤
│ STEP 5: FINAL ANSWER                                     │
│ maxLIS = max(maxLIS, dp[i])                              │
│                                                          │
│ We check every possible ending envelope because the      │
│ longest sequence may end at any index.                   │
│ Return maxLIS.                                           │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│ Sorting: O(n log n)                                      │
│ Nested loops: O(n²)                                      │
│ Total Time: O(n²)                                        │
│ Space: O(n) for the DP array                             │
└──────────────────────────────────────────────────────────┘

*/

*********************************************APPROACH 3rd(OPTIMAL ---> BINARY SEARCH)**********************************

class Solution {// TIME: O(n log n)                           SPACE: O(n)
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {

        int n = envelopes.size();

        // Handle empty input
        if(n == 0) return 0;

        // Step 1: Custom sorting
        auto lambda = [](const vector<int>& a, const vector<int>& b)
        {
            // If widths are equal, sort heights in DESCENDING order.
            // This prevents envelopes with the same width
            // from being counted together in LIS.
            if(a[0] == b[0])
            {
                return a[1] > b[1];
            }

            // Otherwise, sort widths in ASCENDING order.
            return a[0] < b[0];
        };

        sort(envelopes.begin(), envelopes.end(), lambda);

        // Step 2: Create an empty LIS vector.
        // It stores the smallest possible ending heights
        // for increasing subsequences of different lengths.
        vector<int> LIS;

        // Add the height of the first envelope.
        LIS.push_back(envelopes[0][1]);

        // Step 3: Process the remaining envelopes.
        for(int i = 1; i < n; i++)
        {
            // We only consider height because sorting
            // has already handled the width ordering.
            int height = envelopes[i][1];

            // Case 1:
            // If current height is greater than the last height
            // in LIS, we can extend the increasing subsequence.
            if(LIS.back() < height)
            {
                // Add current height at the end.
                // LIS length increases by 1.
                LIS.push_back(height);
            }
            else
            {
                // Case 2:
                // Current height is smaller than or equal to
                // the last height.
                //
                // Find the first element >= current height.
                // lower_bound returns an iterator to that position.
                auto it = lower_bound(LIS.begin(), LIS.end(), height);

                // Replace that element with current height.
                // This keeps a smaller/equal ending height,
                // making it easier to extend the sequence later.
                //
                // LIS length does NOT increase in this case.
                *it = height;
            }
        }

        // Step 4:
        // LIS size gives the maximum number of envelopes
        // that can be nested.
        return LIS.size();
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│ PROBLEM                                                      │
│ Find the maximum number of envelopes that can fit inside     │
│ each other. Both width AND height must be strictly smaller.  │
├──────────────────────────────────────────────────────────────┤
│ STEP 1: SORTING                                              │
│ • Width  → Ascending                                         │
│ • Same width → Height descending                             │
│                                                              │
│ Why? Same-width envelopes cannot fit inside each other.      │
│ Descending height prevents them from being counted together  │
│ in an increasing subsequence.                                │
├──────────────────────────────────────────────────────────────┤
│ STEP 2: APPLY LIS ON HEIGHTS                                 │
│ After sorting, width order is already handled.               │
│ Now we only need to find LIS of the heights.                 │
│                                                              │
│ Example:                                                     │
│ Sorted:   [2,3] [5,4] [6,7] [6,4]                            │
│ Heights:    3     4     7     4                              │
├──────────────────────────────────────────────────────────────┤
│ STEP 3: BUILD LIS VECTOR                                     │
│                                                              │
│ If height > LIS.back():                                      │
│    push_back(height)                                         │
│    → We can extend the increasing subsequence.               │
│                                                              │
│ Otherwise:                                                   │
│    lower_bound() finds the first element >= height.          │
│    Replace that element with the current height.             │
│    → Length stays same, but a smaller ending height          │
│      gives more chances to extend LIS later.                 │
├──────────────────────────────────────────────────────────────┤
│ DRY RUN                                                      │
│                                                              │
│ Height = 3 → LIS = [3]                                       │
│ Height = 4 → LIS = [3,4]       (extend)                      │
│ Height = 7 → LIS = [3,4,7]     (extend)                      │
│ Height = 4 → LIS = [3,4,7]     (replace 4 with 4)            │
│                                                              │
│ Answer = LIS.size() = 3                                      │
├──────────────────────────────────────────────────────────────┤
│ IMPORTANT                                                    │
│ • LIS vector does NOT always store the actual envelope chain.│
│ • It stores the smallest possible ending height for each     │
│   subsequence length.                                        │
│ • Its size gives the length of the actual LIS.               │
│ • lower_bound ensures STRICTLY increasing heights.           │
├──────────────────────────────────────────────────────────────┤
│ COMPLEXITY                                                   │
│ Sorting:       O(n log n)                                    │
│ LIS:           O(n log n)                                    │
│ Total Time:    O(n log n)                                    │
│ Extra Space:   O(n) for LIS                                  │
└──────────────────────────────────────────────────────────────┘

*/
