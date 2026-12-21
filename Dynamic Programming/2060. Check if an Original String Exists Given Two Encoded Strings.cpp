
class Solution {// TIME:  O(n × m × D × 3)                              SPACE: O(n × m × D)
public:
    // dp[i][j][diff + 999]
    // -1 = Not calculated
    //  0 = False
    //  1 = True
    //
    // diff represents the difference between wildcard characters:
    // diff > 0: s1 has more unmatched wildcard characters.
    // diff < 0: s2 has more unmatched wildcard characters.
    // diff = 0: Both sides are balanced.

    int dp[41][41][1999];

    int solve(int i, int j, int diff, string &s1, string &s2, int n, int m)
    {
        // BASE CASE:
        // Both strings are completely processed.
        // They can represent the same original string only
        // if there are no unmatched wildcard characters.
        if(i == n && j == m)
        {
            return diff == 0;
        }

        // MEMOIZATION:
        // Store diff using an offset of 999 because diff can be negative.
        // This converts the range of diff into valid array indices.
        if(dp[i][j][diff + 999] != -1)
        {
            return dp[i][j][diff + 999];
        }

        // CASE 1: Process a number from s1.
        // A number represents one or more wildcard characters.
        if(i < s1.length() && isdigit(s1[i]))
        {
            int num = 0;

            // Try all possible number lengths:
            // Example: "123" can represent 1, 12, or 123.
            // We consider at most 3 digits.
            for(int k = i; k < s1.length() && k < i + 3 && isdigit(s1[k]); k++)
            {
                // Build the number digit by digit.
                num = num * 10 + (s1[k] - '0');

                // Since s1 contributes wildcard characters,
                // increase diff by num.
                if(solve(k + 1, j, diff + num, s1, s2, n, m))
                {
                    return dp[i][j][diff + 999] = true;
                }
            }
        }

        // CASE 2: Process a number from s2.
        if(j < s2.length() && isdigit(s2[j]))
        {
            int num = 0;

            // Try all possible number lengths.
            // Example: "123" can represent 1, 12, or 123.
            for(int k = j; k < s2.length() && k < j + 3 && isdigit(s2[k]); k++)
            {
                // Build the number digit by digit.
                num = num * 10 + (s2[k] - '0');

                // s2 contributes wildcard characters,
                // so decrease diff by num.
                if(solve(i, k + 1, diff - num, s1, s2, n, m))
                {
                    return dp[i][j][diff + 999] = true;
                }
            }
        }

        // CASE 3: diff > 0
        // s1 has extra unmatched wildcard characters.
        // We can match one of them with a letter from s2.
        if(diff > 0 && j < s2.length() && isalpha(s2[j]))
        {
            // Consume one character from s2.
            // This reduces the unmatched difference by 1.
            if(solve(i, j + 1, diff - 1, s1, s2, n, m))
            {
                return dp[i][j][diff + 999] = true;
            }
        }

        // CASE 4: diff < 0
        // s2 has extra unmatched wildcard characters.
        // We can match one of them with a letter from s1.
        if(diff < 0 && i < s1.length() && isalpha(s1[i]))
        {
            // Consume one character from s1.
            // This increases diff towards zero.
            if(solve(i + 1, j, diff + 1, s1, s2, n, m))
            {
                return dp[i][j][diff + 999] = true;
            }
        }

        // CASE 5: diff == 0
        // There are no unmatched wildcard characters.
        // Therefore, both current characters must match.
        if(diff == 0 && i < s1.length() && j < s2.length() && s1[i] == s2[j])
        {
            // Characters match, so move forward in both strings.
            if(solve(i + 1, j + 1, diff, s1, s2, n, m))
            {
                return dp[i][j][diff + 999] = true;
            }
        }

        // None of the possible choices worked.
        // Store false in DP and return.
        return dp[i][j][diff + 999] = false;
    }

    bool possiblyEquals(string s1, string s2)
    {
        int n = s1.length();
        int m = s2.length();

        // Initialize all DP states with -1 (unvisited).
        memset(dp, -1, sizeof(dp));

        // Start from both strings' beginning with no difference.
        return solve(0, 0, 0, s1, s2, n, m);
    }
};

/*

┌──────────────────────────────────────────────────┐
│       LEETCODE 2060: POSSIBLY EQUAL STRINGS      │
├──────────────────────────────────────────────────┤
│ APPROACH: Recursion + Memoization (3D DP)        │
├──────────────────────────────────────────────────┤
│ DP STATE:                                        │
│ dp[i][j][diff + 999]                             │
│                                                  │
│ i    → Current index in s1                       │
│ j    → Current index in s2                       │
│ diff → Difference in unmatched wildcard counts   │
├──────────────────────────────────────────────────┤
│ DIFF MEANING:                                    │
│ diff > 0 → s1 has extra wildcard characters      │
│ diff < 0 → s2 has extra wildcard characters      │
│ diff = 0 → Both sides are balanced               │
├──────────────────────────────────────────────────┤
│ 5 POSSIBLE TRANSITIONS:                          │
│                                                  │
│ 1. Number in s1 → diff + num                     │
│ 2. Number in s2 → diff - num                     │
│ 3. diff > 0 → Consume a letter from s2           │
│                diff - 1                          │
│ 4. diff < 0 → Consume a letter from s1           │
│                diff + 1                          │
│ 5. diff == 0 → Current letters must match        │
│                Move both pointers                │
├──────────────────────────────────────────────────┤
│ NUMBER HANDLING:                                 │
│ Try 1, 2, or 3 digit numbers.                    │
│ Example: "123" → 1, 12, 123                      │
├──────────────────────────────────────────────────┤
│ BASE CASE:                                       │
│ i == n && j == m                                 │
│ Return true only if diff == 0                    │
│                                                  │
│ MEMOIZATION:                                     │
│ -1 → Not calculated                              │
│  0 → False                                       │
│  1 → True                                        │
│                                                  │
│ OFFSET: diff + 999                               │
│ Handles negative diff as a valid array index.    │
├──────────────────────────────────────────────────┤
│ TIME:  O(n × m × D × 3)                          │
│ SPACE: O(n × m × D)                              │
│ D = Number of possible diff values               │
└──────────────────────────────────────────────────┘

*/
