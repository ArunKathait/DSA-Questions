***********************************************APPROACH 1st*****************************************************************

class Solution {// Time Complexity:  O(N)                Space Complexity: O(N)
public:
    vector<string> findRepeatedDnaSequences(string s) {
        int n = s.length();
        vector<string> ans;

        // If string length is less than 10,
        // we cannot form a DNA sequence of length 10.
        if(n < 10)
        {
            return ans;
        }

        // Stores all DNA sequences that we have encountered.
        unordered_set<string> seen;

        // Stores sequences that have already been added to the answer.
        // This prevents adding the same repeated sequence multiple times.
        unordered_set<string> repeated;

        string str;

        // Step 1: Create the first window of size 10.
        for(int i = 0; i < 10; i++)
        {
            str += s[i];
        }

        // Both i and j are initialized to 10.
        // j represents the next character that we need to include.
        int i = 10;
        int j = 10;

        // Store the first window because we have already encountered it.
        seen.insert(str);

        // Step 2: Slide the window through the remaining string.
        while(j < n)
        {
            // Remove the first character of the current window.
            // This keeps the window size at 9 temporarily.
            str.erase(0, 1);

            // Add the next character to make the window size 10 again.
            str += s[j];

            // Step 3: Check whether this sequence has appeared before.
            if(seen.count(str))
            {
                // If it has appeared before, check whether
                // we have already added it to the answer.
                if(!repeated.count(str))
                {
                    // Add this repeated sequence to the answer.
                    ans.push_back(str);

                    // Mark it as already added.
                    repeated.insert(str);
                }
            }
            else
            {
                // First occurrence of this sequence.
                // Store it in the seen set.
                seen.insert(str);
            }

            // Move to the next character.
            j++;
        }

        // Return all DNA sequences that appeared more than once.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│          REPEATED DNA SEQUENCES (LC 187)       │
├────────────────────────────────────────────────┤
│ Approach: Sliding Window + Two Hash Sets       │
│                                                │
│ Window Size: 10                                │
│                                                │
│ 1. Build the first window of 10 characters.    │
│ 2. Insert the first window into seen.          │
│ 3. Slide the window:                           │
│    - Remove first character: str.erase(0, 1)   │
│    - Append next character: str += s[j]        │
│ 4. Check if the window exists in seen.         │
│    - Yes -> Add to ans if not in repeated.     │
│    - No  -> Insert into seen.                  │
│ 5. Return all repeated sequences.              │
│                                                │
│ seen: Stores previously encountered sequences. │
│ repeated: Prevents duplicate answers.          │
│                                                │
│ Time Complexity:  O(N)                         │
│ Space Complexity: O(N)                         │
│                                                │
│ Key Idea: Add each repeated sequence to the    │
│ answer only once, even if it occurs multiple   │
│ times.                                         │
└────────────────────────────────────────────────┘

*/

*************************************************APPROACH 2nd**************************************************************

class Solution {// Time Complexity:  O(N)                       Space Complexity: O(N)
public:
    vector<string> findRepeatedDnaSequences(string s) {
        int n = s.length();

        vector<string> ans;

        // If the string has fewer than 10 characters,
        // we cannot form a DNA sequence of length 10.
        if(n < 10)
        {
            return ans;
        }

        // Stores each DNA sequence of length 10
        // along with its frequency.
        unordered_map<string, int> ump;

        // i = starting index of the window.
        // j = ending index of the window.
        int i = 0;
        int j = 0;

        // Stores the characters of the current window.
        string current;

        // Traverse the entire string.
        while(j < n)
        {
            // Include the current character in the window.
            current += s[j];

            // Process the window whenever its size becomes 10.
            while(j - i + 1 == 10)
            {
                // If this DNA sequence has appeared exactly once
                // before, this is its second occurrence.
                // So, add it to the answer.
                if(ump[current] == 1)
                {
                    ans.push_back(current);
                }

                // Increase the frequency of the current sequence.
                ump[current]++;

                // Remove the first character to slide the window.
                // The window size becomes 9.
                current.erase(0, 1);

                // Move the starting index forward.
                i++;
            }

            // Move the ending index forward.
            j++;
        }

        // Return all repeated DNA sequences.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│          REPEATED DNA SEQUENCES (LC 187)       │
├────────────────────────────────────────────────┤
│ Approach: Sliding Window + Hash Map            │
│ Window Size: 10                                │
│                                                │
│ 1. Expand window using j.                      │
│ 2. When window size becomes 10:                │
│    - Check frequency of current sequence.      │
│    - If frequency == 1, add to answer.         │
│    - Increment frequency in map.               │
│ 3. Remove first character: current.erase(0, 1).│
│ 4. Move starting pointer: i++.                 │
│ 5. Continue until the string ends.             │
│                                                │
│ Hash Map: Stores frequency of each 10-char     │
│           sequence.                            │
│                                                │
│ Key Idea: Add a sequence only on its second    │
│           occurrence.                          │
│                                                │
│ Time Complexity:  O(N)                         │
│ Space Complexity: O(N)                         │
└────────────────────────────────────────────────┘

*/

************************************************APPROACH 3rd***************************************************************

class Solution {// TC ---> O(N)                           SC ---> O(N)
public:
    vector<string> findRepeatedDnaSequences(string s) {
        int n = s.length();

        vector<string> ans;

        // If the string length is less than 10,
        // we cannot form a DNA sequence of length 10.
        if(n < 10)
        {
            return ans;
        }

        // Stores each 10-character DNA sequence
        // along with its frequency.
        unordered_map<string, int> ump;

        // Generate every possible substring of length 10.
        for(int i = 0; i <= n - 10; i++)
        {
            // Extract a substring of length 10 starting at index i.
            string key = s.substr(i, 10);

            // If the frequency is exactly 1,
            // this is the second occurrence of the sequence.
            if(ump[key] == 1)
            {
                // Add the repeated sequence to the answer.
                ans.push_back(key);

                // Increase its frequency.
                ump[key]++;
            }
            else
            {
                // First occurrence (frequency is 0):
                // Store the sequence by increasing its frequency.
                ump[key]++;
            }
        }

        // Return all sequences that appeared more than once.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│          REPEATED DNA SEQUENCES (LC 187)       │
├────────────────────────────────────────────────┤
│ Approach: Fixed Size Sliding Window + Hash Map │
│ Window Size: 10                                │
│                                                │
│ 1. Generate every substring using s.substr(i,10)│
│ 2. Store each substring in unordered_map.      │
│ 3. Check frequency before incrementing:        │
│    - 0  -> First occurrence, increment.        │
│    - 1  -> Second occurrence, add to answer.   │
│    - >1 -> Ignore (avoid duplicate answers).   │
│ 4. Return the answer.                          │
│                                                │
│ Hash Map: Stores frequency of each sequence.   │
│                                                │
│ Time:  O(N × 10) = O(N)                        │
│ Space: O(N)                                    │
│                                                │
│ Key Idea: Add a sequence only on its second    │
│           occurrence.                          │
└────────────────────────────────────────────────┘

*/
