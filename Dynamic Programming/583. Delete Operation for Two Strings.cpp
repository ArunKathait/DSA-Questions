**************************************************APPROACH 1st(MEMOIZATION)***********************************************

class Solution {// Time Complexity:  O(n × m)                Space: O(n × m)
public:
    int solve(int i, int j, int n, int m, string &word1, string &word2, vector<vector<int>>& dp)
    {
        // Base case:
        // If either string is completely traversed,
        // no more common subsequence can be formed.
        if(i >= n || j >= m)
        {
            return 0;
        }

        // If this state is already calculated,
        // return the previously stored LCS length.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // If current characters are equal,
        // include this character in the LCS
        // and move both pointers forward.
        if(word1[i] == word2[j])
        {
            return dp[i][j] = 1 + solve(
                i + 1, j + 1, n, m, word1, word2, dp
            );
        }

        // If characters don't match, we have two choices:

        // Choice 1: Skip the current character of word1.
        int left = solve(i + 1, j, n, m, word1, word2, dp);

        // Choice 2: Skip the current character of word2.
        int right = solve(i, j + 1, n, m, word1, word2, dp);

        // Take the maximum LCS length from both choices
        // and store it in the DP table.
        return dp[i][j] = max(left, right);
    }

    int minDistance(string word1, string word2) {

        int n = word1.size();
        int m = word2.size();

        // DP[i][j] stores the LCS length
        // starting from index i of word1
        // and index j of word2.
        vector<vector<int>>dp(n, vector<int>(m, -1));

        // Calculate the Longest Common Subsequence.
        int lcs = solve(0, 0, n, m, word1, word2, dp);

        // Characters not included in LCS must be deleted
        // from their respective strings.
        return (n - lcs) + (m - lcs);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          LEETCODE 583 – DELETE OPERATION             │
├──────────────────────────────────────────────────────┤
│ Approach: LCS + Memoization (Top-Down DP)            │
│                                                      │
│ Goal: Make both strings equal using minimum deletes. │
│                                                      │
│ DP State:                                            │
│ dp[i][j] = LCS length of remaining strings           │
│            starting from indices i and j.            │
│                                                      │
│ Character Match:                                     │
│ If word1[i] == word2[j]:                             │
│   Include this character in LCS.                     │
│   Move both pointers forward.                        │
│   1 + solve(i+1, j+1)                                │
│                                                      │
│ Character Not Match:                                 │
│ Try both possibilities:                              │
│   1. Skip current character of word1.                │
│   2. Skip current character of word2.                │
│   Take maximum of both results.                      │
│   max(solve(i+1,j), solve(i,j+1))                    │
│                                                      │
│ Base Case:                                           │
│ If i >= n || j >= m, return 0.                       │
│ No more common subsequence is possible.              │
│                                                      │
│ Final Answer:                                        │
│   word1 deletions = n - LCS                          │
│   word2 deletions = m - LCS                          │
│   Answer = (n-LCS) + (m-LCS)                         │
│                                                      │
│ Example:                                             │
│   word1 = "sea", word2 = "eat"                       │
│   LCS = "ea" (length 2)                              │
│   Deletions = (3-2) + (3-2) = 2                      │
│                                                      │
│ Time Complexity:  O(n × m)                           │
│ DP Space:         O(n × m)                           │
│ Recursion Stack:  O(n + m)                           │
└──────────────────────────────────────────────────────┘

*/

**************************************************APPROACH 1st(TABULATION)*********************************************

class Solution {
public:
    int minDistance(string word1, string word2) {

        int n = word1.size();
        int m = word2.size();

        // DP[i][j] stores the LCS length of the
        // remaining strings starting from indices i and j.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        // Base case:
        // If i == n or j == m, LCS is 0.
        // Already initialized with 0.

        // Traverse from bottom-right to top-left
        // because we need dp[i+1][j+1], dp[i+1][j] and dp[i][j+1].
        for(int i = n - 1; i >= 0; i--)
        {
            for(int j = m - 1; j >= 0; j--)
            {
                // If characters match, include the character
                // and move both indices forward.
                if(word1[i] == word2[j])
                {
                    dp[i][j] = 1 + dp[i+1][j+1];
                }
                else
                {
                    // If characters don't match,
                    // skip one character from either string
                    // and take the maximum LCS.
                    int left = dp[i+1][j];
                    int right = dp[i][j+1];

                    dp[i][j] = max(left, right);
                }
            }
        }

        // dp[0][0] contains the complete LCS length.
        int lcs = dp[0][0];

        // Delete all characters not belonging to the LCS.
        return (n - lcs) + (m - lcs);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          LEETCODE 583 – DELETE OPERATION             │
├──────────────────────────────────────────────────────┤
│ Approach: LCS + Tabulation (Bottom-Up DP)            │
│                                                      │
│ Goal: Make both strings equal using minimum deletes. │
│                                                      │
│ DP State:                                            │
│ dp[i][j] = LCS length of remaining strings           │
│            starting from indices i and j.            │
│                                                      │
│ Initialization:                                      │
│ dp[n][j] = 0 and dp[i][m] = 0                        │
│ If either string ends, LCS = 0.                      │
│                                                      │
│ Character Match:                                     │
│ If word1[i] == word2[j]:                             │
│   Include character in LCS.                          │
│   dp[i][j] = 1 + dp[i+1][j+1]                        │
│                                                      │
│ Character Not Match:                                 │
│   Skip one character from either string.             │
│   dp[i][j] = max(dp[i+1][j], dp[i][j+1])             │
│                                                      │
│ Traversal:                                           │
│   i = n-1 to 0                                       │
│   j = m-1 to 0                                       │
│   Reverse traversal ensures dependent states         │
│   are calculated before the current state.           │
│                                                      │
│ Final LCS: dp[0][0]                                  │
│ Final Answer:                                        │
│   (n - LCS) + (m - LCS)                              │
│                                                      │
│ Example:                                             │
│   word1 = "sea", word2 = "eat"                       │
│   LCS = "ea" → length = 2                            │
│   Deletions = (3-2) + (3-2) = 2                      │
│                                                      │
│ Time Complexity:  O(n × m)                           │
│ DP Space:         O(n × m)                           │
│ Extra Stack:      O(1)                               │
└──────────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd(MEMOIZATION)**********************************************

class Solution {// Time Complexity:  O(n × m)                              Space:         O(n × m) 
public:
    int solve(int i, int j, int n, int m, string &word1, string &word2,vector<vector<int>>& dp)
    {
        // Base case 1:
        // If word1 is completely traversed,
        // all remaining characters of word2 must be deleted.
        if(i == n)
        {
            return m - j;
        }

        // Base case 2:
        // If word2 is completely traversed,
        // all remaining characters of word1 must be deleted.
        if(j == m)
        {
            return n - i;
        }

        // If this state is already calculated,
        // return the stored minimum deletion count.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // If current characters are equal,
        // no deletion is required.
        // Keep both characters and move both pointers forward.
        if(word1[i] == word2[j])
        {
            return dp[i][j] = solve(i + 1, j + 1, n, m, word1, word2, dp);
        }

        // If characters don't match, we have two choices:

        // Choice 1:
        // Delete current character of word1
        // and move i forward.
        int deleteLeft = 1 + solve(i + 1, j, n, m, word1, word2, dp);

        // Choice 2:
        // Delete current character of word2
        // and move j forward.
        int deleteRight = 1 + solve(i, j + 1, n, m, word1, word2, dp);

        // Return the minimum deletions among both choices
        // and store the result in the DP table.
        return dp[i][j] = min(deleteLeft, deleteRight);
    }

    int minDistance(string word1, string word2) {

        int n = word1.size();
        int m = word2.size();

        // dp[i][j] stores the minimum deletions required
        // to make the remaining substrings equal,
        // starting from indices i and j.
        vector<vector<int>>dp(n, vector<int>(m, -1));

        // Start comparing both strings from index 0.
        return solve(0, 0, n, m, word1, word2, dp);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          LEETCODE 583 – DELETE OPERATION             │
├──────────────────────────────────────────────────────┤
│ Approach: Direct DP + Memoization                    │
│                                                      │
│ Goal: Make both strings equal with minimum deletions.│
│                                                      │
│ DP State:                                            │
│ dp[i][j] = Minimum deletions to make remaining       │
│            substrings starting at i and j equal.     │
│                                                      │
│ Character Match:                                     │
│ If word1[i] == word2[j]:                             │
│   Keep both characters, move both pointers.          │
│   solve(i+1, j+1)                                    │
│                                                      │
│ Character Not Match:                                 │
│   1. Delete word1[i]: 1 + solve(i+1, j)              │
│   2. Delete word2[j]: 1 + solve(i, j+1)              │
│   Choose minimum of both possibilities.              │
│                                                      │
│ Base Cases:                                          │
│   i == n → Delete remaining word2 → m-j              │
│   j == m → Delete remaining word1 → n-i              │
│                                                      │
│ Final Answer: solve(0, 0)                            │
│                                                      │
│ Example: word1 = "sea", word2 = "eat"                │
│   Delete 's' and 't' → Answer = 2                    │
│                                                      │
│ Time Complexity:  O(n × m)                           │
│ DP Space:         O(n × m)                           │
│ Recursion Stack:  O(n + m)                           │
└──────────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(TABULATION)************************************************

class Solution {// Time Complexity:  O(n × m)                  Space: O(n × m) 
public:
    int minDistance(string word1, string word2) {

        int n = word1.size();
        int m = word2.size();

        // DP[i][j] represents the minimum number of deletions
        // required to make the first i characters of word1
        // and the first j characters of word2 equal.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));

        // Base Case 1:
        // If word2 is empty, we must delete all characters
        // from word1 to make both strings equal.
        // Therefore, deleting i characters requires i operations.
        for(int i = 0; i <= n; i++)
        {
            dp[i][0] = i;
        }

        // Base Case 2:
        // If word1 is empty, we must delete all characters
        // from word2 to make both strings equal.
        // Therefore, deleting j characters requires j operations.
        for(int j = 0; j <= m; j++)
        {
            dp[0][j] = j;
        }

        // Fill the DP table starting from index 1
        // because row 0 and column 0 contain base cases.
        for(int i = 1; i <= n; i++)
        {
            for(int j = 1; j <= m; j++)
            {
                // Compare the current characters.
                // Since DP uses prefix lengths, we access
                // characters using i-1 and j-1.

                if(word1[i - 1] == word2[j - 1])
                {
                    // If characters match, no deletion is required.
                    // Move both strings forward by using
                    // the result of the previous diagonal state.
                    dp[i][j] = dp[i - 1][j - 1];
                }
                else
                {
                    // If characters don't match, we have two choices.

                    // Choice 1:
                    // Delete the current character from word1.
                    // This means considering one less character of word1.
                    int deleteLeft = 1 + dp[i - 1][j];

                    // Choice 2:
                    // Delete the current character from word2.
                    // This means considering one less character of word2.
                    int deleteRight = 1 + dp[i][j - 1];

                    // Choose the option requiring fewer deletions.
                    dp[i][j] = min(deleteLeft, deleteRight);
                }
            }
        }

        // dp[n][m] contains the minimum deletions
        // required to make both complete strings equal.
        return dp[n][m];
    }
};

/*

┌────────────────────────────────────────────────────────┐
│           LEETCODE 583 – DELETE OPERATION              │
├────────────────────────────────────────────────────────┤
│ Approach: Direct DP + Tabulation (Bottom-Up)           │
│                                                        │
│ Goal: Make both strings equal using minimum deletions. │
│                                                        │
│ DP State:                                              │
│ dp[i][j] = Minimum deletions required to make the      │
│            first i characters of word1 and first j     │
│            characters of word2 equal.                  │
│                                                        │
│ Initialization (Base Cases):                           │
│ dp[i][0] = i → Delete all i characters of word1.       │
│ dp[0][j] = j → Delete all j characters of word2.       │
│                                                        │
│ Character Match:                                       │
│ If word1[i-1] == word2[j-1]:                           │
│   Keep both characters; no deletion needed.            │
│   dp[i][j] = dp[i-1][j-1]                              │
│                                                        │
│ Character Not Match:                                   │
│   Two choices:                                         │
│   1. Delete word1[i-1] → 1 + dp[i-1][j]                │
│   2. Delete word2[j-1] → 1 + dp[i][j-1]                │
│                                                        │
│   Choose minimum deletions:                            │
│   dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1])           │
│                                                        │
│ Traversal:                                             │
│   i = 1 to n                                           │
│   j = 1 to m                                           │
│   Fill DP table from top-left to bottom-right.         │
│                                                        │
│ Final Answer:                                          │
│   dp[n][m] = Minimum deletions for both complete       │
│              strings to become equal.                  │
│                                                        │
│ Example:                                               │
│   word1 = "sea", word2 = "eat"                         │
│   Delete 's' and 't' → Both become "ea".               │
│   Answer = 2                                           │
│                                                        │
│ Time Complexity:  O(n × m)                             │
│ DP Space:         O(n × m)                             │
│ Extra Stack:      O(1)                                 │
└────────────────────────────────────────────────────────┘

*/
