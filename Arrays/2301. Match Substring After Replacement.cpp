
class Solution {// TC ---> O(n*m)                          SC ---> O(M)
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.length();
        int m = sub.length();

        // Store allowed character replacements.
        // Key   -> Original character
        // Value -> Set of characters that can replace it
        unordered_map<char,unordered_set<char>> ump;

        // Build the mapping using the given replacement pairs
        for(auto &mapping : mappings)
        {
            int from = mapping[0];
            int to = mapping[1];

            // Store 'to' as a valid replacement for 'from'
            ump[from].insert(to);
        }

        // Try every possible starting position in string s
        // where substring sub of length m can fit
        for(int i = 0; i <= n - m; i++)
        {
            // Assume the current window is a valid match
            bool found = true;

            // Compare each character of sub with the corresponding
            // character in the current window of s
            for(int j = 0; j < m; j++)
            {
                char ch1 = sub[j];       // Character from sub
                char ch2 = s[i + j];     // Corresponding character from s

                // If characters are different, check whether
                // ch1 can be replaced by ch2 using the mappings
                if(ch1 != ch2 && !ump[ch1].count(ch2))
                {
                    // Neither direct match nor valid replacement
                    // So the current window is not a valid match
                    found = false;
                    break;
                }
            }

            // All characters matched either directly or through
            // allowed replacements
            if(found)
            {
                return true;
            }
        }

        // No valid matching window was found
        return false;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Match Replacement (LC 2301)         │
├──────────────────────────────────────────────┤
│ • Approach: HashMap + HashSet                │
│                                              │
│ • Key Idea:                                  │
│   ump stores original char -> valid chars.   │
│   Try every possible window in string s.     │
│   Compare each character of sub with s.      │ 
│   If characters are equal, continue.         │
│   Otherwise, check allowed replacement       │
│   using ump[ch1].count(ch2).                 │
│   If all characters match, return true.      │
│   Otherwise, return false.                   │
│                                              │
│ • Pattern: String Matching + Hashing         │
├──────────────────────────────────────────────┤
│ • Time Complexity:  O(p + (n-m+1) * m)       │
│ • Space Complexity: O(p)                     │
└──────────────────────────────────────────────┘

*/
