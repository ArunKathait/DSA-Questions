*************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// TC ---> O(n × m)                        SC ---> O(n × m) 
public:
    bool solve(int i, int j, int n, int m, string &s, string &p, vector<vector<int>>& dp)
    {
        // BASE CASE 1:
        // Both string and pattern are completely exhausted.
        // This means the entire string matches the entire pattern.
        if(i >= n && j >= m)
        {
            return true;
        }

        // BASE CASE 2:
        // Pattern is exhausted, but some characters
        // are still remaining in the string.
        // So, matching is not possible.
        if(j == m)
        {
            return false;
        }

        // MEMOIZATION:
        // If we have already calculated the answer
        // for the current state (i, j), return it.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // Check whether the current characters match.
        // Two possibilities:
        // 1. Both characters are equal.
        // 2. Pattern contains '.', which matches any character.
        bool firstMatch = false;

        if(i < n && (s[i] == p[j] || p[j] == '.'))
        {
            firstMatch = true;
        }

        // Check whether the NEXT character in the pattern is '*'.
        // '*' applies to the preceding character.
        if(j + 1 < m && p[j + 1] == '*')
        {
            // CHOICE 1: ZERO OCCURRENCES
            // Ignore the current character and '*'.
            // Move pattern pointer by 2.
            // String pointer remains at the same position.
            bool zero = solve(i, j + 2, n, m, s, p, dp);

            // CHOICE 2: ONE OR MORE OCCURRENCES
            // If current characters match:
            // Consume one character from the string.
            // Keep pattern pointer at j because '*' allows
            // the same pattern character to match again.
            bool multiple = firstMatch && solve(i + 1, j, n, m, s, p, dp);

            // Either zero occurrences or multiple occurrences
            // should produce a successful match.
            return dp[i][j] = zero || multiple;
        }

        // NORMAL MATCHING:
        // If there is no '*' and current characters match,
        // move both pointers forward by one.
        // Otherwise, firstMatch is false and the result is false.
        return dp[i][j] = firstMatch && solve(i + 1, j + 1, n, m, s, p, dp);
    }

    bool isMatch(string s, string p) {

        int n = s.length();
        int m = p.length();

        // DP dimensions:
        // (n + 1) rows represent string indices.
        // (m + 1) columns represent pattern indices.
        //
        // -1 means the state has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));

        // Start matching from index 0 of both strings.
        return solve(0, 0, n, m, s, p, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│        LEETCODE 10 – REGULAR EXPRESSION MATCHING         │
├──────────────────────────────────────────────────────────┤
│ Approach: Recursion + Memoization (2D DP)                │
├──────────────────────────────────────────────────────────┤
│ 1. DP STATE                                              │
│    • solve(i, j) checks whether s[i...] matches p[j...]. │
│    • dp[i][j] stores the result of this state.           │
│    • -1 = Not calculated, 0 = False, 1 = True.           │
├──────────────────────────────────────────────────────────┤
│ 2. BASE CASES                                            │
│    • i == n && j == m → Both exhausted → TRUE.           │
│    • j == m → Pattern exhausted but string remains       │
│      → FALSE.                                            │
├──────────────────────────────────────────────────────────┤
│ 3. CHARACTER MATCHING                                    │
│    • s[i] == p[j] → Characters match.                    │
│    • p[j] == '.' → Matches any single character.         │
│    • i < n check prevents invalid s[i] access.           │
├──────────────────────────────────────────────────────────┤
│ 4. HANDLE '*'                                            │
│    • '*' matches zero or more occurrences of preceding   │
│      character.                                          │
│                                                          │
│    A. ZERO OCCURRENCES                                   │
│       solve(i, j + 2)                                    │
│       → Skip preceding character and '*'.                │
│       → String pointer stays, pattern skips two.         │
│                                                          │
│    B. ONE OR MORE OCCURRENCES                            │
│       solve(i + 1, j)                                    │
│       → Only if current characters match.                │
│       → Consume one string character.                    │
│       → Keep pattern pointer same for repetition.        │
│                                                          │
│    • Final result = zero || multiple.                    │
├──────────────────────────────────────────────────────────┤
│ 5. NORMAL MATCHING                                       │
│    • When next pattern character is not '*'.             │
│    • If characters match:                                │
│      solve(i + 1, j + 1)                                 │
│    • Move both pointers forward by one.                  │
├──────────────────────────────────────────────────────────┤
│ 6. MEMOIZATION                                           │
│    • Check dp[i][j] before calculating a state.          │
│    • Store the calculated result in dp[i][j].            │
│    • Avoids recalculating overlapping subproblems.       │
├──────────────────────────────────────────────────────────┤
│ TIME COMPLEXITY                                          │
│ O(n × m) → At most (n+1) × (m+1) DP states.              │
│                                                          │
│ SPACE COMPLEXITY                                         │
│ O(n × m) → 2D DP table.                                  │
│ O(n + m) → Recursion stack.                              │
├──────────────────────────────────────────────────────────┤
│ KEY INTUITION                                            │
│ '.' matches any single character.                        │
│ '*' gives two choices:                                   │
│ 1. Skip preceding character + '*'.                       │
│ 2. Match one character and keep pattern pointer same.    │
│                                                          │
└──────────────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd(TABULATION)***********************************************

class Solution {// TC ---> O(n × m)                          SC ---> O(n × m)
public:
    bool isMatch(string s, string p) {

        int n = s.length();
        int m = p.length();

        // DP table
        // dp[i][j] = Does s[i...] match p[j...]?
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

        // Base case:
        // Both string and pattern are exhausted.
        dp[n][m] = true;

        // Traverse string backwards.
        for(int i = n; i >= 0; i--)
        {
            // Traverse pattern backwards.
            for(int j = m - 1; j >= 0; j--)
            {
                // Check whether current characters match.
                bool firstMatch = false;

                if(i < n && (s[i] == p[j] || p[j] == '.'))
                {
                    firstMatch = true;
                }

                // If next pattern character is '*'
                if(j + 1 < m && p[j + 1] == '*')
                {
                    // Choice 1: Zero occurrences.
                    // Skip current character and '*'.
                    bool zero = dp[i][j + 2];

                    // Choice 2: One or more occurrences.
                    // Consume one string character.
                    // Keep pattern pointer unchanged.
                    bool multiple = firstMatch && dp[i + 1][j];

                    dp[i][j] = zero || multiple;
                }
                else
                {
                    // Normal matching:
                    // Move both pointers forward.
                    dp[i][j] = firstMatch && dp[i + 1][j + 1];
                }
            }
        }

        // Answer for complete string and complete pattern.
        return dp[0][0];
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│     LEETCODE 10 – REGULAR EXPRESSION MATCHING            │
├──────────────────────────────────────────────────────────┤
│ APPROACH: Bottom-Up DP (Tabulation)                      │
├──────────────────────────────────────────────────────────┤
│ 1. DP STATE                                              │
│    dp[i][j] = Can s[i...] match p[j...]?                 │
│    Dimensions = (n+1) × (m+1)                            │
├──────────────────────────────────────────────────────────┤
│ 2. BASE CASE                                             │
│    dp[n][m] = true                                       │
│    Both string and pattern are exhausted.                │
│    All other cells initially false.                      │
├──────────────────────────────────────────────────────────┤
│ 3. LOOP DIRECTION                                        │
│    i = n → 0 (backwards)                                 │
│    j = m-1 → 0 (backwards)                               │
│                                                          │
│    WHY?                                                  │
│    dp[i][j] depends on:                                  │
│    • dp[i][j+2]   → Same row, future column              │
│    • dp[i+1][j]   → Next row, same column                │
│    • dp[i+1][j+1] → Next row, next column                │
├──────────────────────────────────────────────────────────┤
│ 4. CHARACTER MATCHING                                    │
│    firstMatch = i < n &&                                 │
│                 (s[i] == p[j] || p[j] == '.')            │
├──────────────────────────────────────────────────────────┤
│ 5. TRANSITIONS                                           │
│    IF next pattern character is '*':                     │
│                                                          │
│    ZERO OCCURRENCES:                                     │
│    zero = dp[i][j+2]                                     │
│    Skip preceding character and '*'.                     │
│                                                          │
│    ONE OR MORE OCCURRENCES:                              │
│    multiple = firstMatch && dp[i+1][j]                   │
│    Consume string character, keep pattern unchanged.     │
│                                                          │
│    dp[i][j] = zero || multiple                           │
│                                                          │
│    NORMAL MATCH:                                         │
│    dp[i][j] = firstMatch && dp[i+1][j+1]                 │
├──────────────────────────────────────────────────────────┤
│ 6. FINAL ANSWER                                          │
│    return dp[0][0];                                      │
├──────────────────────────────────────────────────────────┤
│ TIME COMPLEXITY                                          │
│    O(n × m) → Every DP cell calculated once.             │
│                                                          │
│ SPACE COMPLEXITY                                         │
│    O(n × m) → 2D DP table.                               │
│    O(1) → Auxiliary space apart from DP table.           │
├──────────────────────────────────────────────────────────┤
│ KEY INTUITION                                            │
│    Memoization: Start at (0,0), explore recursively.     │
│    Tabulation: Start from (n,m), fill backwards.         │
│    Final answer is stored at dp[0][0].                   │
└──────────────────────────────────────────────────────────┘

*/
