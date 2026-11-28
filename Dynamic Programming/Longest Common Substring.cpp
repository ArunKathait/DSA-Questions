**********************************************APPROACH 1st(MEMOIZATION)***************************************************

class Solution {
public:
    int solve(int i, int j, int n, int m, string& s1, string& s2,
              vector<vector<int>>& dp, int& ans)
    {
        // Base case:
        // If either string is exhausted, no more matching characters are possible.
        if(i >= n || j >= m)
        {
            return 0;
        }

        // Memoization:
        // If this state has already been calculated, return its stored result.
        // dp[i][j] represents the length of the common substring
        // starting from index i in s1 and index j in s2.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // Check whether the current characters are equal.
        if(s1[i] == s2[j])
        {
            // Characters match, so increase the substring length by 1.
            // Move diagonally to compare the next characters in both strings.
            int length = 1 + solve(i + 1, j + 1, n, m, s1, s2, dp, ans);

            // Update the maximum length found so far.
            ans = max(ans, length);

            // Store the calculated result in the DP table and return it.
            return dp[i][j] = length;
        }
        else
        {
            // Characters do not match.
            // Since a substring must be continuous, its length becomes 0.
            return dp[i][j] = 0;
        }
    }

    int longestCommonSubstr(string& s1, string& s2) {

        // Calculate the lengths of both strings.
        int n = s1.size();
        int m = s2.size();

        // Create a DP table of size n x m.
        // Initially, -1 means the state has not been calculated yet.
        vector<vector<int>> dp(n, vector<int>(m, -1));

        // Stores the maximum common substring length.
        int ans = 0;

        // Try every possible starting index of the first string.
        for(int i = 0; i < n; i++)
        {
            // Try every possible starting index of the second string.
            for(int j = 0; j < m; j++)
            {
                // Calculate the common substring length starting at (i, j).
                solve(i, j, n, m, s1, s2, dp, ans);
            }
        }

        // Return the maximum common substring length.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Longest Common Substring                     │
├──────────────────────────────────────────────┤
│ Approach: Recursion + Memoization            │
│                                              │
│ DP State:                                    │
│ dp[i][j] = Length of common substring        │
│ starting at index i in s1 and j in s2.       │
│                                              │
│ Base Case:                                   │
│ If i >= n || j >= m, return 0.               │
│                                              │
│ Match:                                       │
│ dp[i][j] = 1 + solve(i+1, j+1)               │
│                                              │
│ Mismatch:                                    │
│ dp[i][j] = 0                                 │
│                                              │
│ 1. Initialize DP table with -1.              │
│ 2. Check if the state is already calculated. │
│ 3. If characters match, move diagonally.     │
│ 4. If they don't match, reset length to 0.   │
│ 5. Try all starting index pairs.             │
│ 6. Update ans with the maximum length.       │
│                                              │
│ Time Complexity:  O(n * m)                   │
│ DP Space:         O(n * m)                   │
│ Recursion Stack:  O(min(n, m))               │
│ Total Space:      O(n * m)                   │
└──────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(TABULATION)********************************************

class Solution {
public:
    int longestCommonSubstr(string& s1, string& s2) {

        // Length of both strings
        int n = s1.size();
        int m = s2.size();

        // Create a DP table of size (n+1) x (m+1).
        // Initialize all cells with 0.
        // Extra row and column handle out-of-boundary cases.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        // Stores the maximum common substring length.
        int ans = 0;

        // Traverse the first string from right to left.
        for(int i = n - 1; i >= 0; i--)
        {
            // Traverse the second string from right to left.
            for(int j = m - 1; j >= 0; j--)
            {
                // If current characters match
                if(s1[i] == s2[j])
                {
                    // Extend the common substring by 1.
                    // Check the next characters using the diagonal cell.
                    dp[i][j] = 1 + dp[i + 1][j + 1];

                    // Update the maximum length found so far.
                    ans = max(ans, dp[i][j]);
                }
                else
                {
                    // Substring must be continuous.
                    // Therefore, mismatch resets the length to 0.
                    dp[i][j] = 0;
                }
            }
        }

        // Return the maximum common substring length.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Longest Common Substring                     │
├──────────────────────────────────────────────┤
│ Approach: Bottom-Up DP (Tabulation)          │
│                                              │
│ DP State:                                    │
│ dp[i][j] = Length of common substring        │
│ starting at index i in s1 and j in s2.       │
│                                              │
│ Base Case:                                   │
│ Initialize entire DP table with 0.           │
│                                              │
│ Match:                                       │
│ dp[i][j] = 1 + dp[i+1][j+1]                  │
│                                              │
│ Mismatch:                                    │
│ dp[i][j] = 0                                 │
│                                              │
│ 1. Traverse both strings backwards.          │
│ 2. Compare characters at i and j.            │
│ 3. If equal, extend using diagonal cell.     │
│ 4. If unequal, reset length to 0.            │
│ 5. Update ans with maximum DP value.         │
│ 6. Return ans, not dp[0][0].                 │
│                                              │
│ Traversal: i = n-1 to 0, j = m-1 to 0        │
│                                              │
│ Time Complexity:  O(n * m)                   │
│ DP Space:         O(n * m)                   │
│ Auxiliary Space:  O(1)                       │
│ Total Space:      O(n * m)                   │
└──────────────────────────────────────────────┘

*/
