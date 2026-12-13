
class Solution {// TC ---> O(N)                               SC ---> O(1)
public:
    string replaceDigits(string s) {
        int n = s.length();

        // Traverse the string at odd indices (1, 3, 5, ...).
        // These positions contain digits.
        for(int i = 1; i < n; i += 2)
        {
            // Get the character immediately before the digit.
            char ch = s[i - 1];

            // Convert the digit character into its integer value.
            // Example: '3' - '0' = 3.
            int shift = s[i] - '0';

            // Shift the previous character forward in the alphabet
            // by the number specified by the digit.
            // Example: 'a' + 3 = 'd'.
            s[i] = ch + shift;
        }

        // Return the modified string.
        return s;
    }
};


/*

┌──────────────────────────────────────────────────┐
│ Problem: Replace All Digits with Characters      │
│ Approach: String Traversal + ASCII Arithmetic    │
├──────────────────────────────────────────────────┤
│ Key Idea:                                        │
│ • Even indices contain characters.               │
│ • Odd indices contain digits.                    │
│ • Convert digit character to integer using:      │
│   s[i] - '0'                                     │
│ • Shift the previous character using:            │
│   s[i] = s[i-1] + shift                          │
│                                                  │
│ Logic:                                           │
│ 1. Start traversal from index 1.                 │
│ 2. Increment i by 2 to visit odd indices.        │
│ 3. Get the previous character.                   │
│ 4. Calculate the digit's integer value.          │
│ 5. Replace the digit with the shifted character. │
├──────────────────────────────────────────────────┤
│ Time Complexity:  O(N)                           │
│ Space Complexity: O(1)                           │
└──────────────────────────────────────────────────┘


+--------------------------------------------------+
|           CHARACTER SHIFT (CIRCULAR)             |
+--------------------------------------------------+
|                                                  |
| Formula:                                         |
| char next = 'a' + (ch - 'a' + 2) % 26;           |
|                                                  |
| Steps:                                           |
| 1. ch - 'a'  -> Convert character to index (0-25)|
| 2. + 2       -> Shift 2 positions forward        |
| 3. % 26      -> Wrap around after 'z'            |
| 4. 'a' + ... -> Convert index back to character  |
|                                                  |
+--------------------------------------------------+
| Example: ch = 'z'                                |
|                                                  |
| 'z' - 'a' = 25                                   |
| 25 + 2     = 27                                  |
| 27 % 26    = 1                                   |
| 'a' + 1    = 'b'                                 |
|                                                  |
+--------------------------------------------------+
| Output: 'b'                                      |
+--------------------------------------------------+

*/
