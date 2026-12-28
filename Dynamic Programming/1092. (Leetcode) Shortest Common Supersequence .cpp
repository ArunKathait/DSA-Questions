
class Solution {// Time:  O(n*m)                         Space: O(n*m) 
public:
    string shortestCommonSupersequence(string str1, string str2) {

        int n = str1.length();
        int m = str2.length();

        // DP table:
        // Rows represent str1 (n characters)
        // Columns represent str2 (m characters)
        //
        // dp[i][j] = minimum length of the shortest common
        // supersequence of str1[i...] and str2[j...]

        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));


        // BASE CASE 1:
        // When str2 is completely exhausted (j == m),
        // we must add all remaining characters of str1.
        //
        // Example: str1 = "abc", str2 = "xy"
        // dp[1][2] = 2 because "bc" is remaining.

        for(int i = 0; i <= n; i++) 
        {
            dp[i][m] = n - i;
        }


        // BASE CASE 2:
        // When str1 is completely exhausted (i == n),
        // we must add all remaining characters of str2.
        //
        // Example:
        // dp[3][0] = 2 because "xy" is remaining.

        for(int j = 0; j <= m; j++) 
        {
            dp[n][j] = m - j;
        }


        // FILL DP TABLE:
        // We move backwards because dp[i][j] depends on
        // the next row and next column.
        //
        // i goes from n-1 to 0
        // j goes from m-1 to 0

        for(int i = n - 1; i >= 0; i--) 
        {
            for(int j = m - 1; j >= 0; j--) 
            {
                // CASE 1: Both current characters are equal.
                // We only need to add the character once.
                // Then move forward in both strings.

                if(str1[i] == str2[j]) 
                {
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                }

                // CASE 2: Characters are different.
                // We have two choices:
                // 1. Take str1[i] and move in str1.
                // 2. Take str2[j] and move in str2.
                //
                // We choose the option that gives the
                // shorter supersequence.

                else 
                {
                    int takeLeft = 1 + dp[i + 1][j];
                    int takeRight = 1 + dp[i][j + 1];

                    dp[i][j] = min(takeLeft, takeRight);
                }
            }
        }


        // RECONSTRUCT THE ACTUAL ANSWER:
        // Start from the beginning of both strings.
        // DP has already calculated the minimum length.

        string ans;
        int i = 0;
        int j = 0;

        while(i < n && j < m) 
        {
            // If characters match, add the character only once
            // and move both pointers.

            if(str1[i] == str2[j]) 
            {
                ans.push_back(str1[i]);
                i++;
                j++;
            }

            // If characters don't match, choose the character
            // whose next state has the smaller remaining SCS length.

            else 
            {
                // Taking str1[i] gives a shorter remaining answer.
                if(dp[i + 1][j] < dp[i][j + 1]) 
                {
                    ans.push_back(str1[i]);
                    i++;
                }

                // Otherwise, take str2[j].
                // In case of a tie, we choose str2[j].
                else 
                {
                    ans.push_back(str2[j]);
                    j++;
                }
            }
        }


        // If str2 is exhausted but str1 still has characters,
        // append all remaining characters of str1.

        while(i < n) 
        {
            ans.push_back(str1[i]);
            i++;
        }


        // If str1 is exhausted but str2 still has characters,
        // append all remaining characters of str2.

        while(j < m) 
        {
            ans.push_back(str2[j]);
            j++;
        }


        // Return the shortest common supersequence.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│       SHORTEST COMMON SUPERSEQUENCE            │
├────────────────────────────────────────────────┤
│ INTUITION:                                     │
│ Build one string containing both input strings │
│ as subsequences, with minimum possible length. │
│                                                │
│ DP STATE:                                      │
│ dp[i][j] = minimum SCS length using remaining  │
│            characters str1[i...] and str2[j...]│
│                                                │
│ BASE CASES:                                    │
│ dp[i][m] = n-i                                 │
│ → str2 is exhausted; append remaining str1.    │
│                                                │
│ dp[n][j] = m-j                                 │
│ → str1 is exhausted; append remaining str2.    │
│                                                │
│ TRANSITIONS:                                   │
│ 1. If str1[i] == str2[j]:                      │
│    Add character only once.                    │
│    dp[i][j] = 1 + dp[i+1][j+1]                 │
│                                                │
│ 2. If characters are different:                │
│    Choice 1: Take str1[i], move i.             │
│    Choice 2: Take str2[j], move j.             │
│                                                │
│    dp[i][j] = 1 + min(                         │
│                   dp[i+1][j],                  │
│                   dp[i][j+1])                  │
│                                                │
│ TABULATION:                                    │
│ i = n-1 → 0                                    │
│ j = m-1 → 0                                    │
│ Fill backwards because current state depends   │
│ on the next row and next column.               │
│                                                │
│ RECONSTRUCTION:                                │
│ Start from i=0, j=0.                           │
│                                                │
│ Same characters → Add once, move both.         │
│ Different characters → Choose smaller DP cost. │
│                                                │
│ If one string finishes → Append the remaining  │
│ characters of the other string.                │
│                                                │
│ No reverse() needed because we build forward.  │
├────────────────────────────────────────────────┤
│ TIME:  O(n*m)                                  │
│ SPACE: O(n*m)                                  │
└────────────────────────────────────────────────┘

*/
