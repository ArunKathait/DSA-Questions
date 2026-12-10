*********************************************APPROACH 1st(MEMOIZATION)****************************************************


class Solution {// Time Complexity: O(n²)             Auxiliary Space: O(n)
public:
    int solve(int n, vector<int>& dp)
    {
        // Base case:
        // If n == 1, we cannot break it further.
        // Return 1 because it can be used as a remaining part
        // when calculating the product of a larger integer.
        if(n == 1)
        {
            return 1;
        }

        // If the answer for n is already calculated,
        // return it instead of solving the same subproblem again.
        if(dp[n] != -1)
        {
            return dp[n];
        }

        // Stores the maximum product possible for integer n.
        int ans = 0;

        // Try every possible first partition.
        // Split n into two parts: j and (n - j).
        for(int j = 1; j < n; j++)
        {
            // Option 1:
            // Do not break the remaining part (n - j) further.
            // Simply multiply both parts.
            int option1 = j * (n - j);

            // Option 2:
            // Break the remaining part (n - j) further.
            // solve(n - j, dp) returns its maximum possible product.
            int option2 = j * solve(n - j, dp);

            // Choose the maximum product among:
            // Previous answer, option1 and option2.
            ans = max(ans, max(option1, option2));
        }

        // Store the calculated answer in DP array
        // and return it.
        return dp[n] = ans;
    }

    int integerBreak(int n) {

        // Initialize DP array with -1.
        // -1 indicates that the subproblem has not been solved yet.
        vector<int> dp(n + 1, -1);

        // Start solving from the original integer n.
        return solve(n, dp);
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Integer Break (LC 343)              │
├──────────────────────────────────────────────┤
│ • Approach: Recursion + Memoization          │
│                                              │
│ • DP State:                                  │
│   dp[n] = Maximum product for integer n.     │
│                                              │
│ • Key Idea:                                  │
│   Try every possible first partition j.      │
│   Split n into j + (n-j).                    │
│                                              │
│   Option 1: j * (n-j)                        │
│   Keep remaining part unchanged.             │
│                                              │
│   Option 2: j * solve(n-j)                   │
│   Break remaining part further.              │
│                                              │
│   Take maximum of both choices.              │
│   Store the result in dp[n].                 │
│                                              │
│ • Base Case: n == 1 → return 1               │
│ • Pattern: DP + Partitioning                 │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n²)               │
│ • Auxiliary Space:       O(n)                │
└──────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)************************************************************

class Solution {// Time Complexity: O(n²)              Auxiliary Space: O(n)
public:
    int integerBreak(int n) {

        // dp[i] stores the maximum product we can obtain
        // by breaking integer i into at least two positive integers.
        vector<int> dp(n + 1, 0);

        // Base case:
        // The maximum product for integer 1 is 1.
        // This value is used when calculating larger integers.
        dp[1] = 1;

        // Calculate answers for integers from 2 to n.
        // We solve smaller subproblems first and build bigger answers.
        for(int i = 2; i <= n; i++)
        {
            // Try every possible first partition of integer i.
            // Split i into j and (i - j).
            for(int j = 1; j < i; j++)
            {
                // Option 1:
                // Keep both parts as they are.
                // Example: i = 5, j = 2
                // Product = 2 * 3 = 6
                int option1 = j * (i - j);

                // Option 2:
                // Keep j as it is, but break (i - j) further.
                // dp[i - j] gives the maximum product
                // obtainable by breaking the remaining part.
                // Example: i = 5, j = 2
                // Product = 2 * dp[3] = 2 * 2 = 4
                int option2 = j * dp[i - j];

                // Store the maximum product among:
                // 1. The previously calculated answer.
                // 2. Keeping both parts unbroken.
                // 3. Breaking the remaining part further.
                dp[i] = max(dp[i], max(option1, option2));
            }
        }

        // Return the maximum product obtained by breaking n.
        return dp[n];
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Integer Break (LC 343)              │
├──────────────────────────────────────────────┤
│ • Approach: Bottom-Up DP (Tabulation)        │
│                                              │
│ • DP State:                                  │
│   dp[i] = Maximum product by breaking i.     │
│                                              │
│ • Key Idea:                                  │
│   1. Start calculating from smaller values.  │
│   2. Try every possible split j + (i-j).     │
│   3. Option 1: j * (i-j)                     │
│      Keep both parts unbroken.               │
│   4. Option 2: j * dp[i-j]                   │
│      Break the remaining part further.       │
│   5. Store the maximum of both choices.      │
│                                              │
│ • Base Case: dp[1] = 1                       │
│ • Pattern: Dynamic Programming + Partition   │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n²)               │
│ • Auxiliary Space:       O(n)                │
└──────────────────────────────────────────────┘

*/

**************************************************APPROACH 3rd(OPTIMAL)***********************************************************

class Solution {// Time Complexity: O(n)                      Auxiliary Space: O(1)
public:
    int integerBreak(int n) {

        // If n = 2, the only possible split is 1 + 1.
        // Maximum product = 1 * 1 = 1.
        if(n == 2)
        {
            return 1;
        }

        // If n = 3, the best split is 1 + 2.
        // Maximum product = 1 * 2 = 2.
        if(n == 3)
        {
            return 2;
        }

        // Stores the product of the selected parts.
        int ans = 1;

        // Greedy idea:
        // Keep extracting 3 because splitting a number into 3s
        // generally gives the maximum product.
        //
        // We stop when n <= 4 to avoid leaving a remainder of 1.
        while(n > 4)
        {
            // Include 3 in our product.
            ans *= 3;

            // Reduce n by 3 because we have used this part.
            n -= 3;
        }

        // Multiply the remaining value (2, 3, or 4)
        // with our accumulated product.
        //
        // We keep 4 as 4 instead of splitting it into 3 + 1,
        // because 2 * 2 = 4 is better than 3 * 1 = 3.
        ans *= n;

        // Return the maximum product.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Integer Break (LC 343)              │
├──────────────────────────────────────────────┤
│ • Approach: Greedy                           │
│                                              │
│ • Key Idea:                                  │
│   1. Handle n = 2 and n = 3 separately.      │
│   2. Extract as many 3s as possible.         │
│   3. Continue while n > 4.                   │
│   4. Multiply ans by 3 and reduce n by 3.    │
│   5. Multiply the remaining n (2, 3, or 4)   │
│      with ans.                               │
│                                              │
│ • Why 3?                                     │
│   Splitting into 3s maximizes the product.   │
│   Avoid remainder 1: 3 + 1 → 2 + 2.          │
│   Because 2 × 2 = 4 > 3 × 1 = 3.             │
│                                              │
│ • Pattern: Greedy + Mathematical Observation │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n)                │
│ • Auxiliary Space:       O(1)                │
└──────────────────────────────────────────────┘

*/
