
class Solution {// Time Complexity: O(N + M)                    Space Complexity: O(N)
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.length();
        int m = t.length();

        // If s is longer than t, matching all characters
        // of s as a subsequence of t is impossible.
        if(n > m)
        {
            return false;
        }

        // leftFirstFreeIndex[i] stores the index in t
        // immediately after matching s[0...i].
        //
        // INT_MAX means we could not match the prefix.
        vector<int> leftFirstFreeIndex(n, INT_MAX);

        int j = 0;

        // Traverse s from left to right.
        // Greedily find each character of s in t.
        for(int i = 0; i < n; i++)
        {
            // Move j forward until s[i] matches t[j].
            while(j < m && s[i] != t[j])
            {
                j++;
            }

            // If we reach the end of t, matching is impossible.
            if(j == m)
            {
                break;
            }

            // Store the index immediately after the match.
            leftFirstFreeIndex[i] = j + 1;

            // Move forward to find the next character.
            j++;
        }

        // rightFirstFreeIndex[i] stores the index in t
        // immediately before matching s[i...n-1].
        //
        // -1 means we could not match the suffix.
        vector<int> rightFirstFreeIndex(n, -1);

        j = m - 1;

        // Traverse s from right to left.
        // Greedily match its suffix in t.
        for(int i = n - 1; i >= 0; i--)
        {
            // Move j backward until s[i] matches t[j].
            while(j >= 0 && s[i] != t[j])
            {
                j--;
            }

            // If we reach before the beginning of t,
            // matching the suffix is impossible.
            if(j < 0)
            {
                break;
            }

            // Store the index immediately before the match.
            rightFirstFreeIndex[i] = j - 1;

            // Move backward to find the previous character.
            j--;
        }

        // Try removing each character s[i].
        for(int i = 0; i < n; i++)
        {
            // Find the first free index in t after matching
            // the prefix s[0...i-1].
            //
            // If i == 0, there is no prefix to match.
            int leftFree = (i - 1 >= 0) ? leftFirstFreeIndex[i - 1] : 0;

            // Find the last free index in t before matching
            // the suffix s[i+1...n-1].
            //
            // If i is the last character, there is no suffix.
            int rightFree = (i + 1 < n) ? rightFirstFreeIndex[i + 1] : m - 1;

            // If the available positions overlap or are adjacent,
            // we can remove s[i] and match the remaining characters.
            if(leftFree <= rightFree)
            {
                return true;
            }
        }

        return false;
    }
};

/*

┌────────────────────────────────────────────────┐
│ Problem: Can Make Subsequence                  │
├────────────────────────────────────────────────┤
│ Approach: Prefix + Suffix Matching             │
│                                                │
│ Key Idea:                                      │
│ • First traversal: Match s from left to right  │
│   and store the next available index in t.     │
│                                                │
│ • Second traversal: Match s from right to left │
│   and store the previous available index in t. │
│                                                │
│ • Try removing each character s[i].            │
│                                                │
│ • Check whether the remaining prefix and       │
│   suffix can be matched without overlapping.   │
│                                                │
│ • If leftFree <= rightFree, a valid match      │
│   exists.                                      │
├────────────────────────────────────────────────┤
│ Time Complexity:       O(N + M)                │
│ Space Complexity:      O(N)                    │
│ Extra Space:           O(N)                    │
└────────────────────────────────────────────────┘

*/
