*************************************************APPROACH 1st(MEMOIZATION)************************************************

class Solution {// Time : O(n × m)                                 DP Space : O(n × m) 
public:
    bool solve(int i, int j, int n, int m, string &s, string &p, vector<vector<int>>& dp)
    {
        // BASE CASE 1:
        // Both string and pattern are completely exhausted.
        // This means the entire string has been matched.
        if(i >= n && j >= m)
        {
            return true;
        }

        // BASE CASE 2:
        // Pattern is exhausted, but string still has characters.
        // Therefore, the entire string cannot be matched.
        if(j >= m)
        {
            return false;
        }

        // MEMOIZATION:
        // If we have already calculated the answer for (i, j),
        // return the stored result instead of recalculating it.
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // CASE 1: Characters match OR pattern contains '?'.
        // '?' can match any single character.
        // Both characters are matched, so move both pointers.
        if(i < s.length() && (s[i] == p[j] || p[j] == '?'))
        {
            return dp[i][j] = solve(i + 1, j + 1, n, m, s, p, dp);
        }

        // CASE 2: Pattern contains '*'.
        // '*' can match zero or more characters.
        if(p[j] == '*')
        {
            // OPTION 1: '*' matches ZERO characters.
            // Skip '*' and move to the next pattern character.
            bool empty = solve(i, j + 1, n, m, s, p, dp);

            // OPTION 2: '*' matches ONE OR MORE characters.
            bool oneOrMore = false;

            // We can consume a character only if the string
            // still has characters remaining.
            if(i < s.length())
            {
                // Consume one character from the string.
                // Keep j unchanged because '*' can match
                // additional characters.
                oneOrMore = solve(i + 1, j, n, m, s, p, dp);
            }

            // If either option successfully matches,
            // the current state is true.
            return dp[i][j] = empty || oneOrMore;
        }

        // CASE 3:
        // Characters don't match, and pattern is neither
        // '?' nor '*'. Hence, matching is impossible.
        return dp[i][j] = false;
    }

    bool isMatch(string s, string p) {

        int n = s.length();
        int m = p.length();

        // DP table:
        // dp[i][j] represents whether s[i...n-1]
        // matches p[j...m-1].
        // -1 means the state has not been calculated yet.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));

        // Start matching from index 0 of both strings.
        return solve(0, 0, n, m, s, p, dp);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│          LEETCODE 44 – WILDCARD MATCHING                 │
│                MEMOIZATION (RECURSION + DP)              │
├──────────────────────────────────────────────────────────┤
│ 1. DP STATE                                              │
│                                                          │
│ solve(i, j) = Does remaining string s[i...n-1]           │
│               match remaining pattern p[j...m-1]?        │
│                                                          │
│ dp[i][j] stores the answer for the state (i, j).         │
│ -1 = Not calculated, 0 = False, 1 = True                 │
├──────────────────────────────────────────────────────────┤
│ 2. BASE CASES                                            │
│                                                          │
│ • i == n && j == m                                       │
│   Both string and pattern exhausted → TRUE               │
│                                                          │
│ • j == m                                                 │
│   Pattern exhausted but string remains → FALSE           │
│                                                          │
│ • dp[i][j] != -1                                         │
│   State already calculated → Return stored answer        │
│                                                          │
│ • i == n and p[j] == '*'                                 │
│   '*' can be skipped (zero characters).                  │
│   If all remaining pattern characters are '*',           │ 
│   the empty string can match.                            │
├──────────────────────────────────────────────────────────┤
│ 3. CHARACTER MATCHING                                    │
│                                                          │
│ If s[i] == p[j] OR p[j] == '?'                           │
│                                                          │
│ Both characters are matched, so move both pointers.      │
│                                                          │
│ solve(i+1, j+1)                                          │
│                                                          │
│ Example:                                                 │
│ s = "abc"                                                │
│ p = "a?c"                                                │
│       ↑                                                  │
│ '?' matches exactly one character.                       │
├──────────────────────────────────────────────────────────┤
│ 4. '*' LOGIC – TWO CHOICES                               │
│                                                          │
│ '*' can match ZERO or MORE characters.                   │
│                                                          │
│ OPTION 1: ZERO CHARACTERS                                │
│                                                          │
│ solve(i, j+1)                                            │
│ → Skip '*' and move to the next pattern character.       │
│                                                          │
│ OPTION 2: ONE OR MORE CHARACTERS                         │
│                                                          │
│ solve(i+1, j)                                            │
│ → Consume one string character.                          │
│ → Keep j unchanged because '*' can match more.           │
│                                                          │
│ FINAL TRANSITION:                                        │
│ dp[i][j] = empty || oneOrMore                            │
│                                                          │
│ If either choice matches, current state is TRUE.         │
├──────────────────────────────────────────────────────────┤
│ 5. MISMATCH                                              │
│                                                          │
│ If characters don't match and pattern is neither         │
│ '?' nor '*', return FALSE.                               │
│                                                          │
│ Example: s[i] = 'a', p[j] = 'b'                          │
│          → No possible match.                            │
├──────────────────────────────────────────────────────────┤
│ 6. COMPLEXITY                                            │
│                                                          │
│ Time Complexity       : O(n × m)                         │
│ DP Space              : O(n × m)                         │
│ Recursion Stack       : O(n + m)                         │
├──────────────────────────────────────────────────────────┤
│                  KEY POINT TO REMEMBER                   │
│                                                          │
│ '?' → Matches EXACTLY ONE character.                     │
│ '*' → Matches ZERO OR MORE characters.                   │
│                                                          │
│ '*' ZERO  → i stays, j moves (i, j+1)                    │
│ '*' MORE  → i moves, j stays (i+1, j)                    │
│                                                          │
│ MAIN TRICK: For '*', either SKIP the star or             │
│             CONSUME a character using the star.          │
└──────────────────────────────────────────────────────────┘

*/

********************************************APPROACH 2nd(TABULATION)*****************************************************

class Solution {// Time Complexity  : O(n × m)                Space Complexity : O(n × m)
public:
    bool isMatch(string s, string p) {

        int n = s.length();
        int m = p.length();

        // DP State:
        // dp[i][j] = Whether string s[i...n-1]
        // matches pattern p[j...m-1].
        //
        // 1 = Match is possible.
        // 0 = Match is not possible.
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        // BASE CASE 1:
        // Both string and pattern are exhausted.
        // An empty string matches an empty pattern.
        dp[n][m] = 1;

        // BASE CASE 2:
        // When string is empty but pattern still has characters.
        //
        // An empty string can match a pattern only if
        // all remaining pattern characters are '*'.
        //
        // '*' can match zero characters, so we skip it
        // and check whether the remaining pattern also matches.
        for(int j = m - 1; j >= 0; j--)
        {
            if(p[j] == '*')
            {
                // Skip '*' and check the next pattern character.
                dp[n][j] = dp[n][j + 1];
            }
            else
            {
                // '?' and normal characters cannot match
                // an empty string.
                dp[n][j] = 0;
            }
        }

        // REVERSE TRAVERSAL:
        // Start from the last character of the string
        // and move towards the first character.
        for(int i = n - 1; i >= 0; i--)
        {
            // Start from the last character of the pattern
            // and move towards the first character.
            for(int j = m - 1; j >= 0; j--)
            {
                // CASE 1: Characters match OR pattern contains '?'.
                //
                // '?' can match exactly one character.
                // Both characters are consumed.
                // Therefore, move both pointers forward.
                if(s[i] == p[j] || p[j] == '?')
                {
                    dp[i][j] = dp[i + 1][j + 1];
                }

                // CASE 2: Pattern contains '*'.
                // '*' can match zero or more characters.
                else if(p[j] == '*')
                {
                    // OPTION 1: '*' matches ZERO characters.
                    //
                    // Skip '*' and move to the next
                    // pattern character.
                    bool empty = dp[i][j + 1];

                    // OPTION 2: '*' matches ONE OR MORE characters.
                    //
                    // Consume one character from the string.
                    // Keep the pattern pointer at the same position
                    // because '*' can match additional characters.
                    bool oneOrMore = dp[i + 1][j];

                    // If either option gives a valid match,
                    // the current state is true.
                    dp[i][j] = empty || oneOrMore;
                }

                // CASE 3: Characters don't match.
                // Pattern is neither '?' nor '*'.
                // Therefore, matching is impossible.
                else
                {
                    dp[i][j] = 0;
                }
            }
        }

        // dp[0][0] tells whether the complete string
        // matches the complete pattern.
        return dp[0][0];
    }
};

/*

┌────────────────────────────────────────────────────────┐
│          LEETCODE 44 – WILDCARD MATCHING               │
│                 TABULATION (BOTTOM-UP DP)              │
├────────────────────────────────────────────────────────┤
│ 1. DP STATE                                            │
│                                                        │
│ dp[i][j] = Does s[i...n-1] match p[j...m-1]?           │
│ 1 = TRUE, 0 = FALSE                                    │
├────────────────────────────────────────────────────────┤
│ 2. BASE CASES                                          │
│                                                        │
│ dp[n][m] = true                                        │
│ Both string and pattern are exhausted.                 │
│                                                        │
│ dp[n][j] = dp[n][j+1] if p[j] == '*'                   │
│ Empty string matches only remaining '*' characters.    │
│                                                        │
│ dp[i][m] = false                                       │
│ Pattern exhausted but string still has characters.     │
├────────────────────────────────────────────────────────┤
│ 3. DP TRANSITIONS                                      │
│                                                        │
│ Same character OR '?':                                 │
│ dp[i][j] = dp[i+1][j+1]                                │
│ Match both characters and move both pointers.          │
│                                                        │
│ '*' → ZERO characters:                                 │
│ dp[i][j] = dp[i][j+1]                                  │
│ Skip '*' and move pattern pointer.                     │
│                                                        │
│ '*' → ONE OR MORE characters:                          │
│ dp[i][j] = dp[i+1][j]                                  │
│ Consume one string character, keep '*' available.      │
│                                                        │
│ FINAL:                                                 │
│ dp[i][j] = dp[i][j+1] || dp[i+1][j]                    │
│                                                        │
│ Mismatch → dp[i][j] = false                            │
├────────────────────────────────────────────────────────┤
│ 4. TRAVERSAL                                           │
│                                                        │
│ i = n-1 → 0                                            │
│ j = m-1 → 0                                            │
│                                                        │
│ Answer = dp[0][0]                                      │
├────────────────────────────────────────────────────────┤
│ 5. COMPLEXITY                                          │
│                                                        │
│ Time  : O(n × m)                                       │
│ Space : O(n × m)                                       │
├────────────────────────────────────────────────────────┤
│ KEY POINT TO REMEMBER                                  │
│                                                        │
│ '?' → Matches EXACTLY ONE character.                   │
│ '*' → Matches ZERO OR MORE characters.                 │
│                                                        │
│ ZERO  → i stays, j moves       (i, j+1)                │
│ MORE  → i moves, j stays       (i+1, j)                │
│                                                        │
│ MAIN TRICK: '*' = SKIP OR CONSUME                      │
└────────────────────────────────────────────────────────┘

*/
