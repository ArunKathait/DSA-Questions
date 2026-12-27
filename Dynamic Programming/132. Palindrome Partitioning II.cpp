*********************************************APPROACH 1st(MEMOIZATION)****************************************************

class Solution {// TC: O(n³)                             SC: O(n)
public:

    // Checks whether substring s[start...end] is a palindrome
    bool isPalindrome(int start, int end, string &s)
    {
        // Compare characters from both ends
        while(start < end)
        {
            // If characters don't match, it is not a palindrome
            if(s[start] != s[end])
            {
                return false;
            }

            // Move towards the middle
            start++;
            end--;
        }

        // All characters matched, so it is a palindrome
        return true;
    }

    // Returns the minimum number of palindrome partitions
    // required for the substring s[index...n-1]
    int solve(int index, int n, string &s, vector<int>& dp)
    {
        // Base case:
        // If we reach the end, no substring is left to partition
        if(index >= n)
        {
            return 0;
        }

        // If this index was already calculated,
        // return the previously stored result
        if(dp[index] != -1)
        {
            return dp[index];
        }

        // Stores the minimum number of palindrome substrings
        // required from the current index to the end
        int minCost = INT_MAX;

        // Try every possible ending position
        for(int j = index; j < n; j++)
        {
            // We can select this substring only if it is a palindrome
            if(isPalindrome(index, j, s))
            {
                // CHOOSE:
                // Select substring s[index...j]

                // EXPLORE:
                // Recursively partition the remaining string
                // Add 1 because we selected one palindrome substring
                int cost = 1 + solve(j + 1, n, s, dp);

                // Keep the minimum number of palindrome substrings
                minCost = min(minCost, cost);
            }
        }

        // Store the minimum result for this index
        // so that we don't calculate it again
        return dp[index] = minCost;
    }

    int minCut(string s) {
        int n = s.length();

        // dp[i] = minimum number of palindrome substrings
        // required to partition s[i...n-1]
        vector<int> dp(n, -1);

        // solve(0) returns the minimum NUMBER OF PARTITIONS.
        // For k palindrome substrings, cuts required = k - 1.
        return solve(0, n, s, dp) - 1;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       PALINDROME PARTITIONING II – LEETCODE 132          │
├──────────────────────────────────────────────────────────┤
│ PATTERN: Recursion + Memoization (Top-Down DP)           │
│                                                          │
│ PROBLEM: Find minimum cuts required to divide a string   │
│          into substrings where every substring is        │
│          a palindrome.                                   │
├──────────────────────────────────────────────────────────┤
│ 1. isPalindrome(start, end, s):                          │
│    - Compare characters from both ends.                  │
│    - Move start forward and end backward.                │
│    - If any characters differ → return false.            │
│    - If all characters match → return true.              │
│                                                          │
│ 2. solve(index):                                         │
│    - Finds minimum palindrome SUBSTRINGS needed          │
│      to partition the remaining suffix s[index...n-1].   │
│                                                          │
│ 3. BASE CASE:                                            │
│    index >= n → return 0.                                │
│    No characters are left to partition.                  │
│                                                          │
│ 4. MEMOIZATION:                                          │
│    dp[index] != -1 → return stored result.               │
│    Avoids recalculating the same suffix.                 │
├──────────────────────────────────────────────────────────┤
│ CHOICE / TRANSITION:                                     │
│                                                          │
│ for(j = index; j < n; j++)                               │
│                                                          │
│    Try every possible substring s[index...j].            │
│                                                          │
│    If isPalindrome(index, j, s):                         │
│                                                          │
│       cost = 1 + solve(j + 1, n, s, dp);                 │
│                                                          │
│       1 → Count current palindrome substring.            │
│       solve(j+1) → Process remaining string.             │
│                                                          │
│       minCost = min(minCost, cost);                      │
│                                                          │
│    Store result: dp[index] = minCost.                    │
├──────────────────────────────────────────────────────────┤
│ EXAMPLE: s = "aab"                                       │
│                                                          │
│ Possible partitions:                                     │
│    "a" | "a" | "b"  → 3 substrings, 2 cuts               │
│    "aa" | "b"      → 2 substrings, 1 cut                 │
│                                                          │
│ solve(0) = 2 (minimum palindrome substrings)             │
│                                                          │
│ FINAL ANSWER:                                            │
│    Minimum cuts = Minimum partitions - 1                 │
│                   = 2 - 1 = 1                            │
│                                                          │
│    return solve(0, n, s, dp) - 1;                        │
├──────────────────────────────────────────────────────────┤
│ WHY SUBTRACT 1?                                          │
│ k substrings require exactly k-1 separators (cuts).      │
│ Example: 3 substrings → 2 cuts; 2 substrings → 1 cut.    │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│                                                          │
│ TC: O(n³)                                                │
│     O(n) states × O(n) choices × O(n) palindrome check.  │
│                                                          │
│ SC: O(n)                                                 │
│     DP array + recursion stack.                          │
├──────────────────────────────────────────────────────────┤
│ KEY IDEA:                                                │
│ Try every palindrome → Count 1 partition → Recursively   │
│ solve remaining suffix → Minimize partitions →           │
│ Subtract 1 to get minimum cuts.                          │
└──────────────────────────────────────────────────────────┘

*/

*************************************************APPROACH 2nd(TABULATION)************************************************

class Solution {// TC: O(n³)                            SC: O(n)
public:

    // Checks whether substring s[start...end] is a palindrome
    bool isPalindrome(int start, int end, string &s)
    {
        // Compare characters from both ends
        while(start < end)
        {
            // If characters don't match, it is not a palindrome
            if(s[start] != s[end])
            {
                return false;
            }

            // Move towards the middle
            start++;
            end--;
        }

        // All characters matched, so it is a palindrome
        return true;
    }

    int minCut(string s) {
        int n = s.length();

        // dp[i] = Minimum number of palindrome substrings
        //         required to partition s[i...n-1]
        vector<int> dp(n + 1);

        // Base case:
        // When index reaches n, no characters are left,
        // so zero more palindrome substrings are required
        dp[n] = 0;

        // Calculate DP from right to left
        // We already know dp[n], so start from n-1
        for(int i = n - 1; i >= 0; i--)
        {
            // Stores the minimum number of palindrome
            // substrings needed from the current index i
            int minCost = INT_MAX;

            // Try every possible ending position j
            for(int j = i; j < n; j++)
            {
                // Check whether substring s[i...j] is a palindrome
                if(isPalindrome(i, j, s))
                {
                    // CHOOSE:
                    // Select the current palindrome substring s[i...j]

                    // EXPLORE:
                    // dp[j+1] gives the minimum palindrome
                    // substrings needed for the remaining suffix
                    //
                    // Add 1 for the current selected substring
                    int cost = 1 + dp[j + 1];

                    // Keep the minimum number of palindrome
                    // substrings among all possible choices
                    minCost = min(minCost, cost);
                }
            }

            // Store the best answer for the current starting index
            // Do this after trying every possible ending index j
            dp[i] = minCost;
        }

        // dp[0] gives minimum palindrome SUBSTRINGS.
        // For k substrings, we need exactly k-1 cuts.
        return dp[0] - 1;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       PALINDROME PARTITIONING II – LEETCODE 132          │
├──────────────────────────────────────────────────────────┤
│ PATTERN: Bottom-Up DP (Tabulation)                       │
│                                                          │
│ PROBLEM: Find minimum cuts required to divide a string   │
│          into substrings such that every substring is    │
│          a palindrome.                                   │
├──────────────────────────────────────────────────────────┤
│ 1. PALINDROME CHECK:                                     │
│    isPalindrome(start, end, s)                           │
│    - Compare characters from both ends.                  │
│    - Move start forward and end backward.                │
│    - Mismatch → return false.                            │
│    - All characters match → return true.                 │
├──────────────────────────────────────────────────────────┤
│ 2. DP STATE:                                             │
│    dp[i] = Minimum number of palindrome SUBSTRINGS       │
│            needed to partition s[i...n-1].               │
│                                                          │
│    We calculate the answer for every suffix of string.   │
│                                                          │
│ 3. BASE CASE:                                            │
│    dp[n] = 0                                             │
│    When index reaches n, no characters remain.           │
│    Therefore, zero more partitions are needed.           │
├──────────────────────────────────────────────────────────┤
│ 4. TRAVERSAL:                                            │
│    i = n-1 to 0 → Process suffixes right to left.        │
│    j = i to n-1   → Try every possible ending position.  │
│                                                          │
│    Why right to left?                                    │
│    dp[j+1] must already be calculated before using it.   │
├──────────────────────────────────────────────────────────┤
│ 5. CHOICE / TRANSITION:                                  │
│                                                          │
│    If s[i...j] is a palindrome:                          │
│                                                          │
│       cost = 1 + dp[j+1];                                │
│                                                          │
│    1       → Count the current palindrome substring.     │
│    dp[j+1] → Minimum partitions for remaining suffix.    │
│                                                          │
│    minCost = min(minCost, cost);                         │
│                                                          │
│    After trying ALL ending positions j:                  │
│       dp[i] = minCost;                                   │
├──────────────────────────────────────────────────────────┤
│ 6. DRY RUN: s = "aab"                                    │
│                                                          │
│    "a" | "a" | "b"  → 3 partitions, 2 cuts               │
│    "aa" | "b"       → 2 partitions, 1 cut                │
│                                                          │
│    dp[3] = 0  → Empty suffix                             │
│    dp[2] = 1  → "b"                                      │
│    dp[1] = 2  → "a" | "b"                                │
│    dp[0] = 2  → "aa" | "b"                               │
├──────────────────────────────────────────────────────────┤
│ 7. FINAL ANSWER:                                         │
│                                                          │
│    dp[0] = Minimum palindrome SUBSTRINGS                 │
│                                                          │
│    Cuts = Partitions - 1                                 │
│    return dp[0] - 1;                                     │
│                                                          │
│    Why -1? For k substrings, only k-1 separators         │
│    are needed to divide them.                            │
├──────────────────────────────────────────────────────────┤
│ 8. COMPLEXITY:                                           │
│    TC: O(n³)                                             │
│        n states × n choices × O(n) palindrome check.     │
│    SC: O(n)                                              │
│        1D DP array (excluding input string).             │
├──────────────────────────────────────────────────────────┤
│ KEY IDEA:                                                │
│ Start from the end → Try every possible palindrome →     │
│ Count current partition + remaining DP → Minimize        │
│ partitions → Subtract 1 to get minimum cuts.             │
└──────────────────────────────────────────────────────────┘

*/
