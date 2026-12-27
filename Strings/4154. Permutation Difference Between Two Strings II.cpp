*************************************************APPROACH 1st***********************************************************

class Solution {// Time:  O(n) average                           Space: O(n) 
public:
    long long findPermutationDifference(string s, string t) {

        int n = s.length();
        int m = t.length();

        // Map each character of s to all its indices
        unordered_map<char, vector<int>> ump1;

        for(int i = 0; i < n; i++)
        {
            ump1[s[i]].push_back(i);
        }

        // Map each character of t to all its indices
        unordered_map<char, vector<int>> ump2;

        for(int j = 0; j < m; j++)
        {
            ump2[t[j]].push_back(j);
        }

        long long ans = 0;

        // Traverse string s to process each distinct character
        for(int i = 0; i < n; i++)
        {
            // Check whether this character is still present in the map
            // Once processed, we erase it to avoid processing it again
            if(ump1.find(s[i]) != ump1.end())
            {
                // Get all positions of the current character in s
                vector<int> &vec1 = ump1[s[i]];

                // Get all positions of the same character in t
                vector<int> &vec2 = ump2[s[i]];

                // Compare corresponding positions of the character
                for(int j = 0; j < vec1.size(); j++)
                {
                    // Add the absolute difference between the positions
                    ans += abs(vec1[j] - vec2[j]);
                }

                // Remove the processed character from both maps
                // This ensures that each distinct character is processed only once
                ump1.erase(s[i]);
                ump2.erase(s[i]);
            }
        }

        // Return the total permutation difference
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│          PERMUTATION DIFFERENCE                │
├────────────────────────────────────────────────┤
│ Approach: HashMap + Vector of Indices          │
│                                                │
│ Problem: Find the sum of absolute differences  │
│ between corresponding character positions in   │
│ two permutation strings.                       │
├────────────────────────────────────────────────┤
│ STEP 1: Build two maps                         │
│                                                │
│ ump1: character -> indices in s                │
│ ump2: character -> indices in t                │
│                                                │
│ Example:                                       │
│ s = "aabc"                                     │
│ t = "abca"                                     │
│                                                │
│ ump1: a->[0,1], b->[2], c->[3]                 │
│ ump2: a->[0,3], b->[1], c->[2]                 │
├────────────────────────────────────────────────┤
│ STEP 2: Traverse string s                      │
│                                                │
│ Check if the character exists in ump1.         │
│ If already erased, skip it.                    │
├────────────────────────────────────────────────┤
│ STEP 3: Get both position vectors              │
│                                                │
│ vec1 = ump1[s[i]]                              │
│ vec2 = ump2[s[i]]                              │
│                                                │
│ STEP 4: Calculate differences                  │
│                                                │
│ ans += abs(vec1[j] - vec2[j])                  │
│                                                │
│ Compare corresponding occurrences of each      │
│ character and add their differences.           │
├────────────────────────────────────────────────┤
│ STEP 5: Erase processed character              │
│                                                │
│ ump1.erase(s[i]);                              │
│ ump2.erase(s[i]);                              │
│                                                │
│ Avoids processing the same character again.    │
├────────────────────────────────────────────────┤
│ KEY IDEA: Group all occurrences of a character │
│ together and process each distinct character   │
│ only once.                                     │
├────────────────────────────────────────────────┤
│ Time Complexity:  O(n) average                 │
│ Space Complexity: O(n)                         │
└────────────────────────────────────────────────┘

*/ 

************************************************APPROACH 2nd*************************************************************

class Solution {// Time  : O(n)                              Space : O(n)
public:
    long long findPermutationDifference(string s, string t) {

        // Stores all positions of each character in string s.
        // positions[0] -> positions of 'a'
        // positions[1] -> positions of 'b'
        // ...
        // positions[25] -> positions of 'z'
        vector<vector<int>> positions(26);

        // Traverse string s and store the indices of each character.
        for(int i = 0; i < s.length(); i++) 
        {
            // Convert character into an index from 0 to 25.
            // Example: 'a' - 'a' = 0, 'b' - 'a' = 1
            int charIndex = s[i] - 'a';

            // Store the current position of this character.
            // If a character occurs multiple times, all its positions
            // will be stored in the same vector.
            positions[charIndex].push_back(i);
        }

        // Maintains which occurrence of a character should be used next.
        // Initially, every character's occurrence counter is 0.
        vector<int> nextOccurrence(26, 0);

        // Stores the sum of absolute differences between positions.
        long long totalDifference = 0;

        // Traverse string t and find the corresponding position
        // of each character in string s.
        for(int j = 0; j < t.length(); j++) 
        {
            // Convert the current character into an index from 0 to 25.
            int charIndex = t[j] - 'a';

            // Get the next unused position of this character from s
            // and calculate the absolute difference between positions.
            totalDifference += abs(j - positions[charIndex][nextOccurrence[charIndex]]);

            // Move to the next occurrence of this character.
            // This is important when a character appears multiple times.
            nextOccurrence[charIndex]++;
        }

        // Return the total permutation difference.
        return totalDifference;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          PERMUTATION DIFFERENCE                      │
├──────────────────────────────────────────────────────┤
│ PROBLEM:                                             │
│ Find the sum of absolute differences between the     │
│ positions of matching characters in s and t.         │
├──────────────────────────────────────────────────────┤
│ APPROACH:                                            │
│ 1. Store the positions of every character in s.      │
│ 2. Traverse string t character by character.         │
│ 3. Find the corresponding position of that character │
│    from the positions array.                         │
│ 4. Calculate the absolute difference and add it      │
│    to the answer.                                    │
├──────────────────────────────────────────────────────┤
│ DATA STRUCTURES:                                     │
│                                                      │
│ positions[26]:                                       │
│ → A vector of 26 vectors, one for each alphabet.     │
│ → Stores ALL positions of each character in s.       │
│                                                      │
│ nextOccurrence[26]:                                  │
│ → Initially all values are 0.                        │
│ → Tracks which occurrence of a character to use.     │
│ → Incremented after matching each occurrence.        │
├──────────────────────────────────────────────────────┤
│ KEY LOGIC:                                           │
│                                                      │
│ positions[charIndex][nextOccurrence[charIndex]]      │
│ → Fetches the next available position of the         │
│   current character in s.                            │
│                                                      │
│ abs(j - position)                                    │
│ → Calculates the absolute difference between         │
│   positions in t and s.                              │
│                                                      │
│ nextOccurrence[charIndex]++                          │
│ → Moves to the next occurrence for duplicate chars.  │
├──────────────────────────────────────────────────────┤
│ EXAMPLE:                                             │
│ s = "aabc"                                           │
│ t = "abca"                                           │
│                                                      │
│ positions[a] = [0, 1]                                │
│ positions[b] = [2]                                   │
│ positions[c] = [3]                                   │
│                                                      │
│ Differences = |0-0| + |1-2| + |2-3| + |3-1|          │
│             = 0 + 1 + 1 + 2 = 4                      │
├──────────────────────────────────────────────────────┤
│ COMPLEXITY:                                          │
│ Time  : O(n) — Each string is traversed once.        │
│ Space : O(n) — Stores character positions.           │
└──────────────────────────────────────────────────────┘

*/
