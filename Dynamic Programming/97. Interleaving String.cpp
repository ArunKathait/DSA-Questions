************************************************APPROACH 1st(3-D MEMOIZATION)**********************************************

class Solution {//  TIME: O(n × m × N)                                       DP SPACE: O(n × m × N)  
public:
    bool solve(int i, int j, int k, int n, int m, int N, string &s1, string &s2, string &s3,
    vector<vector<vector<int>>> &dp)
    {
        // Base case:
        // If all characters of s1, s2 and s3 are processed,
        // then s3 is successfully formed.
        if(i >= n && j >= m && k >= N)
        {
            return true;
        }

        // If s3 is exhausted but s1 or s2 still has characters,
        // we cannot form the required interleaving.
        if(k >= N)
        {
            return false;
        }

        // Check whether this state has already been calculated.
        // dp[i][j][k] stores whether s3 can be formed
        // using the remaining characters of s1 and s2.
        if(dp[i][j][k] != -1)
        {
            return dp[i][j][k];
        }

        // Option 1: Take the current character from s1.
        int takeFromS1 = 0;

        // Check that s1 is not exhausted and its current
        // character matches the current character of s3.
        if(i < n && s1[i] == s3[k])
        {
            // Move to the next character in s1 and s3.
            // j remains unchanged because we did not use s2.
            takeFromS1 = solve(i + 1, j, k + 1, n, m, N, s1, s2, s3, dp);
        }

        // Option 2: Take the current character from s2.
        int takeFromS2 = 0;

        // Check that s2 is not exhausted and its current
        // character matches the current character of s3.
        if(j < m && s2[j] == s3[k])
        {
            // Move to the next character in s2 and s3.
            // i remains unchanged because we did not use s1.
            takeFromS2 = solve(i, j + 1, k + 1, n, m, N, s1, s2, s3, dp);
        }

        // If either choosing from s1 or s2 gives a valid
        // interleaving, the current state is also valid.
        // Store the result to avoid recalculating this state.
        return dp[i][j][k] = takeFromS1 || takeFromS2;
    }

    bool isInterleave(string s1, string s2, string s3) {

        int n = s1.length();
        int m = s2.length();
        int N = s3.length();

        // If the combined lengths of s1 and s2 do not
        // equal the length of s3, interleaving is impossible.
        if(n + m != N)
        {
            return false;
        }

        // 3D DP array:
        // i ranges from 0 to n.
        // j ranges from 0 to m.
        // k ranges from 0 to N.
        //
        // -1 means the state has not been calculated.
        // 0 means false.
        // 1 means true.
        vector<vector<vector<int>>> dp(n + 1,vector<vector<int>>(m + 1,vector<int>(N + 1, -1)));

        // Start checking from the first character
        // of all three strings.
        return solve(0, 0, 0, n, m, N, s1, s2, s3, dp);
    }
};

/*

┌────────────────────────────────────────────────────────┐
│       LEETCODE 97: INTERLEAVING STRING                 │
│       APPROACH: RECURSION + 3D MEMOIZATION             │
├────────────────────────────────────────────────────────┤
│ PROBLEM:                                               │
│ Check whether s3 can be formed using all characters    │
│ of s1 and s2 while maintaining their original order.   │
├────────────────────────────────────────────────────────┤
│ DP STATE:                                              │
│ dp[i][j][k]                                            │
│ Represents whether remaining s1 and s2 can form        │
│ the remaining s3 starting from indexes i, j and k.     │
├────────────────────────────────────────────────────────┤
│ TWO POSSIBLE CHOICES:                                  │
│                                                        │
│ 1. TAKE FROM s1:                                       │
│    If s1[i] == s3[k],                                  │
│    move to solve(i+1, j, k+1).                         │
│                                                        │
│ 2. TAKE FROM s2:                                       │
│    If s2[j] == s3[k],                                  │
│    move to solve(i, j+1, k+1).                         │
├────────────────────────────────────────────────────────┤
│ DP TRANSITION:                                         │
│ dp[i][j][k] = takeFromS1 || takeFromS2                 │
│                                                        │
│ If either choice successfully forms s3, return true.   │
├────────────────────────────────────────────────────────┤
│ BASE CASES:                                            │
│                                                        │
│ 1. i==n && j==m && k==N                                │
│    All strings processed → TRUE.                       │
│                                                        │
│ 2. k>=N                                                │
│    s3 exhausted before s1 and s2 → FALSE.              │
│                                                        │
│ 3. n+m != N                                            │
│    Different total lengths → FALSE.                    │
├────────────────────────────────────────────────────────┤
│ INITIALIZATION:                                        │
│ dp[n+1][m+1][N+1] = -1                                 │
│ -1 = Not calculated                                    │
│  0 = False                                             │
│  1 = True                                              │
│                                                        │
│ INITIAL CALL: solve(0, 0, 0)                           │
├────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                            │
│ Time       : O(n × m × N) upper bound                  │
│ DP Space   : O(n × m × N)                              │
│ Stack      : O(N)                                      │
├────────────────────────────────────────────────────────┤
│ IMPORTANT OBSERVATION:                                 │
│ Every character taken from s1 or s2 also consumes      │
│ exactly one character from s3.                         │
│                                                        │
│ Therefore: k = i + j                                   │
│                                                        │
│ k is dependent on i and j, so we can remove the        │
│ third dimension and optimize 3D DP into 2D DP.         │
└────────────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(2-D MEMOIZATION)******************************************
class Solution {//  Time : O(n × m)                                  DP Space : O(n × m)
public:
    bool solve(int i, int j, int n, int m, int N, string &s1, string &s2, string &s3,
    vector<vector<int>> &dp)
    {
        // Base case:
        // If all characters of s1, s2 and s3 are processed,
        // then s3 is successfully formed.
        if(i >= n && j >= m && i + j >= N)
        {
            return true;
        }

        // If s3 is exhausted but s1 or s2 still has
        // characters remaining, interleaving is impossible.
        if(i + j >= N)
        {
            return false;
        }

        // Check if the current state is already calculated.
        // -1 = Not calculated
        //  0 = False
        //  1 = True
        if(dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // Current index of s3 is i + j.
        // We don't need a separate k variable because
        // every character taken from s1 or s2 consumes
        // exactly one character from s3.

        // Choice 1: Take the current character from s1.
        int takeFromS1 = 0;

        // Check that s1 is not exhausted and its current
        // character matches the current character of s3.
        if(i < n && s1[i] == s3[i + j])
        {
            // Move to the next character in s1.
            // j remains unchanged.
            // s3 index automatically increases because i increases.
            takeFromS1 = solve(i + 1, j, n, m, N, s1, s2, s3, dp);
        }

        // Choice 2: Take the current character from s2.
        int takeFromS2 = 0;

        // Check that s2 is not exhausted and its current
        // character matches the current character of s3.
        if(j < m && s2[j] == s3[i + j])
        {
            // Move to the next character in s2.
            // i remains unchanged.
            // s3 index automatically increases because j increases.
            takeFromS2 = solve(i, j + 1, n, m, N, s1, s2, s3, dp);
        }

        // If either choice successfully forms s3,
        // the current state is also true.
        // Store the result to avoid recalculating this state.
        return dp[i][j] = takeFromS1 || takeFromS2;
    }

    bool isInterleave(string s1, string s2, string s3) {

        int n = s1.length();
        int m = s2.length();
        int N = s3.length();

        // If combined lengths of s1 and s2 are not equal
        // to s3, interleaving is impossible.
        if(n + m != N)
        {
            return false;
        }

        // Create a 2D DP array.
        // i ranges from 0 to n.
        // j ranges from 0 to m.
        // -1 indicates that the state is not calculated.
        vector<vector<int>> dp(n + 1,vector<int>(m + 1, -1));

        // Start recursion from the first character
        // of both input strings.
        return solve(0, 0, n, m, N, s1, s2, s3, dp);
    }
};

/*

┌────────────────────────────────────────────────────┐
│       LEETCODE 97: INTERLEAVING STRING             │
│       2D RECURSION + MEMOIZATION                   │
├────────────────────────────────────────────────────┤
│ APPROACH:                                          │
│ Match characters of s1 and s2 with s3 while        │
│ maintaining the original order of both strings.    │
├────────────────────────────────────────────────────┤
│ DP STATE:                                          │
│ dp[i][j] = Can remaining s1 and s2 form s3?        │
│                                                    │
│ INDEX RELATION:                                    │
│ k = i + j                                          │
│ Current character of s3 = s3[i+j]                  │
├────────────────────────────────────────────────────┤
│ TWO CHOICES:                                       │
│                                                    │
│ 1. TAKE FROM s1:                                   │
│    If s1[i] == s3[i+j]                             │
│    → solve(i+1, j)                                 │
│                                                    │
│ 2. TAKE FROM s2:                                   │
│    If s2[j] == s3[i+j]                             │
│    → solve(i, j+1)                                 │
├────────────────────────────────────────────────────┤
│ TRANSITION:                                        │
│ dp[i][j] = takeFromS1 || takeFromS2                │
│                                                    │
│ BASE CASES:                                        │
│ 1. i==n && j==m → TRUE (all processed)             │
│ 2. i+j>=N → FALSE (s3 exhausted)                   │
│ 3. n+m!=N → FALSE (length mismatch)                │
├────────────────────────────────────────────────────┤
│ INITIALIZATION:                                    │
│ dp[n+1][m+1] = -1                                  │
│ -1 = Not calculated | 0 = False | 1 = True         │
│ Initial call: solve(0, 0)                          │
├────────────────────────────────────────────────────┤
│ COMPLEXITY:                                        │
│ Time       : O(n × m)                              │
│ DP Space   : O(n × m)                              │
│ Stack      : O(n + m)                              │
├────────────────────────────────────────────────────┤
│ KEY OBSERVATION:                                   │
│ k = i + j, so no need for a separate k variable.   │
│ 3D DP can be optimized into 2D DP.                 │
└────────────────────────────────────────────────────┘

*/

************************************************APPROACH 3rd(TABULATION)**************************************************

class Solution {// TIME : O(n × m)                          DP SPACE : O(n × m)
public:
    bool isInterleave(string s1, string s2, string s3) {

        int n = s1.length();
        int m = s2.length();
        int N = s3.length();

        // The total length of s1 and s2 must equal s3.
        // Otherwise, s3 cannot be formed by interleaving s1 and s2.
        if(n + m != N)
        {
            return false;
        }

        // dp[i][j] represents:
        // Can we form the remaining string s3[i+j...]
        // using the remaining characters s1[i...] and s2[j...]?
        //
        // Initially, all states are false.
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

        // Base case:
        // If both s1 and s2 are completely processed,
        // then the remaining part of s3 is also empty.
        // Therefore, it is a valid interleaving.
        dp[n][m] = true;

        // Reverse tabulation:
        // Start from the last indexes of s1 and s2
        // and move towards index 0.
        //
        // We go backwards because:
        // dp[i][j] depends on dp[i+1][j] and dp[i][j+1].
        for(int i = n; i >= 0; i--)
        {
            for(int j = m; j >= 0; j--)
            {
                // We have already initialized this base case.
                // No need to calculate it again.
                if(i == n && j == m)
                {
                    continue;
                }

                // These variables represent the two possible choices.
                // Initially, neither choice is successful.
                bool takeFromS1 = false;
                bool takeFromS2 = false;

                // CHOICE 1: Take the current character from s1.
                //
                // i < n ensures that s1 is not exhausted.
                // s1[i] must match the current required character of s3.
                //
                // Current index in s3 = i + j
                // because we have already consumed i characters from s1
                // and j characters from s2.
                if(i < n && s1[i] == s3[i + j])
                {
                    // If characters match, move to the next character of s1.
                    // j remains unchanged because we did not take from s2.
                    //
                    // Check whether the remaining strings can be formed.
                    takeFromS1 = dp[i + 1][j];
                }

                // CHOICE 2: Take the current character from s2.
                //
                // j < m ensures that s2 is not exhausted.
                // s2[j] must match the current required character of s3.
                if(j < m && s2[j] == s3[i + j])
                {
                    // If characters match, move to the next character of s2.
                    // i remains unchanged because we did not take from s1.
                    //
                    // Check whether the remaining strings can be formed.
                    takeFromS2 = dp[i][j + 1];
                }

                // If either choice successfully forms the remaining s3,
                // then the current state is also true.
                dp[i][j] = takeFromS1 || takeFromS2;
            }
        }

        // We start with both strings at index 0.
        // Therefore, dp[0][0] tells us whether the complete s3
        // can be formed by interleaving s1 and s2.
        return dp[0][0];
    }
};

/*

┌────────────────────────────────────────────────────────┐
│          LEETCODE 97: INTERLEAVING STRING              │
│                REVERSE TABULATION                      │
├────────────────────────────────────────────────────────┤
│ PROBLEM:                                               │
│ Check whether s3 can be formed by interleaving s1      │
│ and s2 while maintaining the original order of chars.  │
├────────────────────────────────────────────────────────┤
│ DP STATE:                                              │
│ dp[i][j] = Can remaining s1[i...] and s2[j...]         │
│            form the remaining s3[i+j...]?              │
│                                                        │
│ INDEX RELATION:                                        │
│ k = i + j                                              │
│ We have already consumed i chars from s1 and           │
│ j chars from s2, so the next s3 index is i+j.          │
├────────────────────────────────────────────────────────┤
│ BASE CASE:                                             │
│ dp[n][m] = true                                        │
│ Both s1 and s2 are exhausted, so s3 is also exhausted. │
│                                                        │
│ LENGTH CHECK:                                          │
│ If n + m != N, return false.                           │
├────────────────────────────────────────────────────────┤
│ TWO POSSIBLE CHOICES:                                  │
│                                                        │
│ 1. TAKE FROM s1:                                       │
│    Condition: i < n && s1[i] == s3[i+j]                │
│    Next state: dp[i+1][j]                              │
│    Only i increases; j remains unchanged.              │
│                                                        │
│ 2. TAKE FROM s2:                                       │
│    Condition: j < m && s2[j] == s3[i+j]                │
│    Next state: dp[i][j+1]                              │
│    Only j increases; i remains unchanged.              │
├────────────────────────────────────────────────────────┤
│ TRANSITION:                                            │
│                                                        │
│ takeFromS1 = dp[i+1][j]  (if characters match)         │
│ takeFromS2 = dp[i][j+1]  (if characters match)         │
│                                                        │
│ dp[i][j] = takeFromS1 || takeFromS2                    │
│                                                        │
│ OR (||) because either one successful choice           │
│ is sufficient to form the remaining string.            │
├────────────────────────────────────────────────────────┤
│ TABULATION ORDER:                                      │
│                                                        │
│ for(i = n; i >= 0; i--)                                │
│     for(j = m; j >= 0; j--)                            │
│                                                        │
│ Start from bottom-right (n,m) and move towards (0,0).  │
│ Reverse order is required because each state depends   │
│ on dp[i+1][j] and dp[i][j+1].                          │
├────────────────────────────────────────────────────────┤
│ FINAL ANSWER:                                          │
│ dp[0][0]                                               │
│ Both strings start from index 0.                       │
├────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                            │
│ Time       : O(n × m)                                  │
│ DP Space   : O(n × m)                                  │
├────────────────────────────────────────────────────────┤
│ KEY OBSERVATIONS:                                      │
│ 1. No separate k dimension is needed because k=i+j.    │
│ 2. Character order of both input strings is preserved. │
│ 3. If both choices fail, the current state is false.   │
│ 4. Boundary checks prevent accessing exhausted strings.│
└────────────────────────────────────────────────────────┘

*/
