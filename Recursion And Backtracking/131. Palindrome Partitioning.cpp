
class Solution {// TC: O(n × 2ⁿ)                            SC: O(n)
public:

    // Function to check whether substring s[start...end] is palindrome
    bool isPalindrome(int start, int end, string &s)
    {
        // Compare characters from both ends
        while(start < end)
        {
            // If characters don't match, it is not a palindrome
            if(s[start] != s[end])
            {
                return false;
            }

            // Move towards the middle
            start++;
            end--;
        }

        // All characters matched, so it is a palindrome
        return true;
    }

    // Recursive function to generate all palindrome partitions
    void solve(int index, int n, string &s, vector<string>& temp, vector<vector<string>>& ans)
    {
        // Base case: All characters have been partitioned
        if(index >= n)
        {
            // Store the current valid partition
            ans.push_back(temp);
            return;
        }

        // Try every possible ending position for the current substring
        for(int j = index; j < n; j++)
        {
            // Check whether substring s[index...j] is palindrome
            if(isPalindrome(index, j, s))
            {
                // CHOOSE:
                // Add the palindrome substring to the current partition
                temp.push_back(s.substr(index, j - index + 1));

                // EXPLORE:
                // Recursively partition the remaining string
                // Start from the next index after j
                solve(j + 1, n, s, temp, ans);

                // BACKTRACK:
                // Remove the last chosen substring
                // So we can try another possible partition
                temp.pop_back();
            }
        }
    }

    vector<vector<string>> partition(string s) {

        int n = s.length();

        // Stores all possible valid palindrome partitions
        vector<vector<string>> ans;

        // Stores the current partition being constructed
        vector<string> temp;

        // Start recursion from index 0
        solve(0, n, s, temp, ans);

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          PALINDROME PARTITIONING – LC 131            │
├──────────────────────────────────────────────────────┤
│ Pattern: Backtracking + Recursion                    │
│                                                      │
│ Problem: Partition string into substrings such that  │
│          every substring is a palindrome.            │
├──────────────────────────────────────────────────────┤
│ INTUITION:                                           │
│ Start from index 0 and try every possible substring. │
│ Choose only palindromes and recursively process the  │
│ remaining string to generate all valid partitions.   │
├──────────────────────────────────────────────────────┤
│ isPalindrome(start, end):                            │
│ Compare characters from both ends.                   │
│ If all match → Palindrome, otherwise false.          │
│                                                      │
│ solve(index):                                        │
│ Generates partitions starting from index.            │
│                                                      │
│ BASE CASE:                                           │
│ index >= n → All characters processed.               │
│ Store current temp in ans.                           │
├──────────────────────────────────────────────────────┤
│ CHOICE / RECURSION:                                  │
│                                                      │
│ for(j = index; j < n; j++)                           │
│                                                      │
│ 1. Check substring s[index...j] is palindrome.       │
│ 2. push_back() → Select the palindrome.              │
│ 3. solve(j + 1) → Process remaining string.          │
│ 4. pop_back() → Undo choice (Backtracking).          │
├──────────────────────────────────────────────────────┤
│ EXAMPLE: s = "aab"                                   │
│                                                      │
│ Partition 1: ["a", "a", "b"]                         │
│ Partition 2: ["aa", "b"]                             │
├──────────────────────────────────────────────────────┤
│ IMPORTANT:                                           │
│ index = Starting position of remaining string.       │
│ j     = Ending position of chosen substring.         │
│ j+1   = Next unprocessed position.                   │
│ temp  = Current partition.                           │
│ ans   = All valid partitions.                        │
├──────────────────────────────────────────────────────┤
│ TC: O(n × 2ⁿ) upper bound                            │
│ SC: O(n) auxiliary (recursion + temp), excluding     │
│     output.                                          │
├──────────────────────────────────────────────────────┤
│ KEY IDEA: Choose → Explore → Backtrack → Repeat.     │
└──────────────────────────────────────────────────────┘

*/
