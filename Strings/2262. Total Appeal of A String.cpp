****************************************************APPROACH 1st(BRUTE FORCE)***********************************************

class Solution {// Time:  O(n²) average                  Space: O(26) for lowercase characters 
public:
    long long appealSum(string s) {
        int n = s.length();

        // Stores the sum of appeal of all substrings.
        long long ans = 0;

        // Fix the starting index of the substring.
        for(int i = 0; i < n; i++)
        {
            // Create a new set for every starting index.
            // It stores distinct characters in the current substring.
            unordered_set<char> st;

            // Expand the substring by moving the ending index.
            for(int j = i; j < n; j++)
            {
                // Insert the current character into the set.
                // If the character already exists, it won't be inserted again.
                st.insert(s[j]);

                // Set size represents the number of distinct characters
                // in the current substring s[i...j].
                // Therefore, it is the appeal of this substring.
                ans += st.size();
            }
        }

        // Return the sum of appeals of all possible substrings.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│ LeetCode 2262 – Total Appeal of A String         │
├──────────────────────────────────────────────────┤
│ Approach: Brute Force + Hash Set                 │
│                                                  │
│ INTUITION:                                       │
│ Generate every possible substring and calculate  │
│ the number of distinct characters in it.         │
│                                                  │
│ WORKING:                                         │
│ 1. Outer loop (i): Fix the starting index.       │
│ 2. Create an empty unordered_set for each i.     │
│ 3. Inner loop (j): Expand the substring.         │
│ 4. Insert s[j] into the set.                     │
│ 5. Duplicate characters are automatically        │
│    ignored by unordered_set.                     │
│ 6. st.size() gives distinct characters in        │
│    the current substring s[i...j].               │
│ 7. Add st.size() to ans for every substring.     │
│                                                  │
│ EXAMPLE: s = "abb"                               │
│                                                  │
│ Substrings       Appeal                          │
│ "a"                1                             │
│ "ab"               2                             │
│ "abb"              2                             │
│ "b"                1                             │
│ "bb"               1                             │
│ "b"                1                             │
│                                                  │
│ Total Appeal = 1 + 2 + 2 + 1 + 1 + 1 = 8         │
│                                                  │
│ KEY OBSERVATIONS:                                │
│ • Each (i, j) represents one substring.          │
│ • Set maintains distinct characters dynamically. │
│ • Reset set when starting a new substring group. │
│ • long long prevents overflow in the sum.        │
│                                                  │
│ TIME:  O(n²) average – two nested loops.         │
│ SPACE: O(1) – at most 26 lowercase characters.   │
└──────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd(OPTIMAL)****************************************************

class Solution {// TIME:  O(n)                          SPACE: O(26) 
public:
    long long appealSum(string s) {
        int n = s.length();

        // Stores the last occurrence index of each character.
        // Initially, -1 means the character has never appeared.
        vector<int> lastOccurrence(26, -1);

        long long totalAppeal = 0;

        for(int currentIndex = 0; currentIndex < n; currentIndex++)
        {
            // Convert current character into an array index (0 to 25).
            int characterIndex = s[currentIndex] - 'a';

            // Number of valid starting positions:
            // The current character must be the FIRST occurrence
            // of this character inside the substring.
            //
            // We cannot start at or before its previous occurrence.
            int validStartingPositions = currentIndex - lastOccurrence[characterIndex];

            // Number of possible ending positions:
            // A substring can end at the current index or
            // at any position after the current index.
            int possibleEndingPositions = n - currentIndex;

            // Each combination of a valid starting and ending position
            // creates one substring where the current character
            // contributes exactly 1 new distinct character.
            long long currentContribution = 1LL * validStartingPositions * possibleEndingPositions;

            // Add the current character's contribution to the answer.
            totalAppeal += currentContribution;

            // Update the last occurrence of the current character.
            lastOccurrence[characterIndex] = currentIndex;
        }

        return totalAppeal;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│ LeetCode 2262 – Total Appeal of A String             │
├──────────────────────────────────────────────────────┤
│ APPROACH: Contribution Technique                     │
│                                                      │
│ INTUITION:                                           │
│ Instead of generating every substring and counting   │
│ distinct characters, calculate the contribution of   │
│ each character directly.                             │
│                                                      │
│ KEY IDEA:                                            │
│ Consider the current character at index i.           │
│ Count substrings where this occurrence is the FIRST  │
│ occurrence of that character.                        │
│ Each such substring gets +1 appeal from it.          │
│                                                      │
│ VARIABLES:                                           │
│ lastOccurrence[ch] = Previous index of this char.    │
│ Initially -1 means the character hasn't appeared.    │
│                                                      │
│ FORMULA:                                             │
│                                                      │
│ (currentIndex - lastOccurrence[ch])                  │
│                    ×                                 │
│ (n - currentIndex)                                   │
│                                                      │
│ LEFT PART – VALID STARTING POSITIONS:                │
│ Starts must be after the previous occurrence.        │
│ Includes the current index itself.                   │
│                                                      │
│ RIGHT PART – POSSIBLE ENDING POSITIONS:              │
│ Ends can be at the current index or any index        │
│ after it, up to n-1.                                 │
│                                                      │
│ WHY MULTIPLY?                                        │
│ Every valid starting position can combine with       │
│ every possible ending position to form a substring.  │
│                                                      │
│ EXAMPLE: "abcdabe"                                   │
│ Second 'a' is at index 4; previous 'a' is at 0.      │
│                                                      │
│ Valid starts = 4 (indices 1, 2, 3, 4)                │
│ Possible ends = 3 (indices 4, 5, 6)                  │
│                                                      │
│ Contribution = 4 × 3 = 12                            │
│                                                      │
│ UPDATE:                                              │
│ lastOccurrence[ch] = currentIndex                    │
│ Update after calculating contribution.               │
│                                                      │
│ INITIALIZATION:                                      │
│ lastOccurrence[] = -1                                │
│                                                      │
│ TIME COMPLEXITY:  O(n) – one traversal of string.    │
│ SPACE COMPLEXITY: O(26) – lowercase alphabet array.  │
└──────────────────────────────────────────────────────┘

*/

************************************************APPROACH 3rd(SLIDING WINDOW)**********************************************

class Solution {// TIME:  O(26 × n) = O(n)                       SPACE: O(26) = O(1)
public:
    // Counts all substrings having at most k distinct characters.
    long long atMostK(string &s, int k) {

        if(k <= 0) return 0;

        int n = s.length();

        // Frequency of each character in the current window.
        vector<int> freq(26, 0);

        int left = 0;
        int distinct = 0;

        long long count = 0;

        for(int right = 0; right < n; right++)
        {
            // Include the current character in the window.
            int index = s[right] - 'a';

            if(freq[index] == 0)
            {
                distinct++;
            }

            freq[index]++;

            // Shrink the window until distinct characters <= k.
            while(distinct > k)
            {
                int leftIndex = s[left] - 'a';

                freq[leftIndex]--;

                if(freq[leftIndex] == 0)
                {
                    distinct--;
                }

                left++;
            }

            // Every substring ending at right and starting
            // from left to right has at most k distinct characters.
            count += (right - left + 1);
        }

        return count;
    }

    long long appealSum(string s) {

        long long totalAppeal = 0;

        // Maximum possible distinct lowercase characters = 26.
        for(int k = 1; k <= 26; k++)
        {
            // Exactly k = At most k - At most (k - 1).
            long long exactlyK = atMostK(s, k) - atMostK(s, k - 1);

            // Each substring with exactly k distinct characters
            // contributes k to the total appeal.
            totalAppeal += (long long)k * exactlyK;
        }

        return totalAppeal;
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│ LeetCode 2262 – Total Appeal of A String                     │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: Sliding Window + AtMostK + ExactlyK                │
│                                                              │
│ INTUITION:                                                   │
│ Appeal of a substring = number of distinct characters.       │
│ Instead of generating every substring, group substrings      │
│ according to their number of distinct characters.            │
│                                                              │
│ MAIN FORMULA:                                                │
│ Total Appeal = Σ (k × countExactlyK(k))                      │
│                                                              │
│ HOW TO FIND EXACTLY K?                                       │
│                                                              │
│ ExactlyK(k) = AtMostK(k) - AtMostK(k - 1)                    │
│                                                              │
│ AtMostK(k) counts all substrings having at most k distinct   │
│ characters.                                                  │
│ Subtracting AtMostK(k-1) leaves only substrings having       │
│ exactly k distinct characters.                               │
│                                                              │
│ SLIDING WINDOW WORKING:                                      │
│ 1. Expand the window by moving right.                        │
│ 2. Store character frequencies in a frequency array.         │
│ 3. If a character's frequency becomes 1, increase distinct.  │
│ 4. If distinct > k, move left and reduce frequencies until   │
│    the window has at most k distinct characters.             │
│ 5. Add (right - left + 1) to the count.                      │
│                                                              │
│ WHY (right - left + 1)?                                      │
│ Every substring ending at right and starting from            │
│ left through right is valid:                                 │
│                                                              │
│ s[left...right], s[left+1...right], ..., s[right...right]    │
│                                                              │
│ FINAL CALCULATION:                                           │
│ For every k from 1 to 26:                                    │
│   exactlyK = atMostK(k) - atMostK(k-1)                       │
│   answer += k × exactlyK                                     │
│                                                              │
│ TIME: O(26 × n) = O(n)                                       │
│       26 is the fixed lowercase English alphabet size.       │
│ SPACE: O(26) = O(1)                                          │
└──────────────────────────────────────────────────────────────┘

*/
