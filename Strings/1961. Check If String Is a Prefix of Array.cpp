**********************************************APPROACH 1st*************************************************************
class Solution {// Time Complexity:  O(m + n)                 Space Complexity: O(m)
public:
    bool isPrefixString(string s, vector<string>& words) {

        // Stores the concatenation of words starting from index 0
        string combine;

        // Iterate through words one by one
        for(auto &str : words)
        {
            // Append the current word to combine
            combine += str;

            // If the combined string matches s,
            // it means s is formed using a prefix of words
            if(combine == s)
            {
                return true;
            }

            // If combine becomes longer than s,
            // it can never become equal to s by adding more words
            if(combine.size() > s.size())
            {
                return false;
            }
        }

        // If we finish iterating through all words
        // without finding an exact match, s is not a prefix string
        return false;
    }
};

/*

┌────────────────────────────────────────────────┐
│          CHECK IF STRING IS PREFIX (LC 1961)   │
├────────────────────────────────────────────────┤
│ Approach: Greedy + String Concatenation        │
│                                                │
│ Key Idea:                                      │
│ Concatenate words one by one, starting from    │
│ index 0, and check whether the combined        │
│ string matches s.                              │
│                                                │
│ Steps:                                         │
│ 1. Initialize an empty string combine.         │
│ 2. Append each word to combine.                │
│ 3. If combine == s, return true.               │
│ 4. If combine.size() > s.size(), return false. │
│ 5. If all words are exhausted, return false.   │
│                                                │
│ Example:                                       │
│ s = "ilove"                                    │
│ words = ["i", "love", "leetcode"]              │
│                                                │
│ "i" → "ilove" → Match!                         │
│                                                │
│ Time Complexity:  O(m + n)                     │
│ Space Complexity: O(m)                         │
│                                                │
│ m = length of s                                │
│ n = total length of all words                  │
└────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(OPTIMAL)******************************************************

class Solution {// Time:  O(min(n, m))                           Space: O(1)
public:
    bool isPrefixString(string s, vector<string>& words) {

        // Length of the target string
        int n = s.length();

        // Pointer to track the current character in s
        int i = 0;

        // Iterate through words starting from the first word
        for(auto &word : words)
        {
            // Check each character of the current word
            for(auto &ch : word)
            {
                // Make sure we haven't reached the end of s
                // and the current character matches s[i]
                if(i < n && ch == s[i])
                {
                    // Move to the next character in s
                    i++;
                }
                else
                {
                    // If characters don't match, or s is already
                    // completely matched, the prefix is invalid
                    return false;
                }
            }

            // If all characters of s are matched,
            // we have formed s using a prefix of words
            if(i == n)
            {
                return true;
            }
        }

        // If we finish processing all words without matching s,
        // then s cannot be formed using a prefix of words
        return false;
    }
};

/*

┌────────────────────────────────────────────────┐
│          CHECK IF STRING IS PREFIX (LC 1961)   │
├────────────────────────────────────────────────┤
│ Approach: Greedy + Two Pointers                │
│                                                │
│ Key Idea:                                      │
│ Match each character of words with s[i].       │
│ Process words in order, starting from index 0. │
│                                                │
│ Steps:                                         │
│ 1. Initialize i = 0 to track s's index.        │
│ 2. Iterate through each word.                  │
│ 3. Compare every character with s[i].          │
│ 4. If matched, increment i.                    │
│ 5. If mismatch or i >= n, return false.        │
│ 6. If i == n, return true.                     │
│                                                │
│ Example:                                       │
│ s = "ilove"                                    │
│ words = ["i", "love", "leetcode"]              │
│                                                │
│ i → l → o → v → e                              │
│ All characters matched → true                  │
│                                                │
│ Time:  O(min(n, m)) character comparisons      │
│ Space: O(1) auxiliary space                    │
│                                                │
│ n = length of s                                │
│ m = total characters in words                  │
└────────────────────────────────────────────────┘

*/
