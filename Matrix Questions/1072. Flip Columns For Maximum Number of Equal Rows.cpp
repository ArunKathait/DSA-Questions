********************************************APPROACH 1st(BRUTE FORCE)*************************************************

class Solution {// TIME:  O(n² × m)                         SPACE: O(m)
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {

        // n = total number of rows
        // m = total number of columns
        int n = matrix.size();
        int m = matrix[0].size();

        // Stores the maximum number of rows
        // that can be made uniform (all 0s or all 1s).
        int maxRows = 0;

        // Consider every row as the reference row.
        for(auto &currentRow : matrix)
        {
            // Create the inverted (complement) version
            // of the current row.
            //
            // 0 becomes 1
            // 1 becomes 0
            //
            // Example:
            // currentRow = {0, 1, 0, 1}
            // inverted   = {1, 0, 1, 0}

            vector<int> inverted(m);

            for(int col = 0; col < m; col++)
            {
                inverted[col] = (currentRow[col] == 0) ? 1 : 0;
            }

            // Count rows that are either:
            // 1. Exactly equal to currentRow.
            // 2. Exactly equal to inverted.
            //
            // Both types can become uniform together
            // by flipping the appropriate columns.

            int count = 0;

            for(auto &row : matrix)
            {
                // If the row matches currentRow or its complement,
                // it belongs to the same compatible group.
                if(row == currentRow || row == inverted)
                {
                    count++;
                }
            }

            // Update the maximum compatible group size.
            maxRows = max(maxRows, count);
        }

        // Return the largest number of rows
        // that can be made uniform after column flips.
        return maxRows;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       1072. FLIP COLUMNS FOR MAXIMUM EQUAL ROWS      │
├──────────────────────────────────────────────────────┤
│ APPROACH: ROW COMPARISON + INVERTED ROW              │
├──────────────────────────────────────────────────────┤
│                                                      │
│ 1. SELECT A REFERENCE ROW                            │
│    currentRow = current row from matrix              │
│                                                      │
│ 2. CREATE ITS INVERTED VERSION                       │
│    0 becomes 1                                       │
│    1 becomes 0                                       │
│                                                      │
│    Example:                                          │
│    currentRow = {0,1,0,1}                            │
│    inverted   = {1,0,1,0}                            │
│                                                      │
│ 3. COMPARE WITH EVERY ROW                            │
│    if(row == currentRow || row == inverted)          │
│        count++;                                      │
│                                                      │
│    Identical rows and complementary rows belong      │
│    to the same compatible group.                     │
│                                                      │
│ 4. UPDATE MAXIMUM COUNT                              │
│    maxRows = max(maxRows, count);                    │
│                                                      │
│ 5. RETURN maxRows                                    │
│                                                      │
├──────────────────────────────────────────────────────┤
│ KEY OBSERVATION:                                     │
│ Identical rows become all 0s together, while their   │
│ complementary rows become all 1s together.           │
│                                                      │
├──────────────────────────────────────────────────────┤
│ TIME:  O(n² × m)                                     │
│ SPACE: O(m)                                          │
├──────────────────────────────────────────────────────┤
│ REMEMBER:                                            │
│ SAME ROW + INVERTED ROW = COMPATIBLE GROUP           │
└──────────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd(OPTIMAL)**************************************************

class Solution {// TIME:  O(n × m) average                        SPACE: O(n × m)
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {

        // n = total number of rows
        // m = total number of columns
        int n = matrix.size();
        int m = matrix[0].size();

        // Hash map to store the frequency of each normalized pattern.
        // Key   = normalized row pattern
        // Value = number of rows having that pattern
        unordered_map<string, int> ump;

        // Traverse every row of the matrix.
        for(int row = 0; row < n; row++)
        {
            // Stores the normalized representation of the current row.
            string pattern;

            // Take the first element as the reference value.
            int firstVal = matrix[row][0];

            // Traverse all columns of the current row.
            for(int col = 0; col < m; col++)
            {
                // Normalize the row:
                //
                // If the current element is equal to the first element,
                // append 'M' to the pattern.
                //
                // If the current element is different from the first element,
                // append 'N' to the pattern.
                //
                // This makes identical and complementary rows
                // produce the same normalized pattern.

                pattern += (firstVal == matrix[row][col]) ? 'M' : 'N';
            }

            // Increase the frequency of this normalized pattern.
            // Rows with the same pattern can be made uniform
            // using the same set of column flips.
            ump[pattern]++;
        }

        // Stores the maximum frequency among all patterns.
        int maxRows = 0;

        // Traverse the hash map to find the pattern
        // that occurs the maximum number of times.
        for(auto &it : ump)
        {
            // it.first  = normalized pattern
            // it.second = frequency of that pattern
            maxRows = max(maxRows, it.second);
        }

        // Return the maximum number of rows
        // that can become uniform after column flips.
        return maxRows;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       1072. FLIP COLUMNS FOR MAXIMUM EQUAL ROWS          │
├──────────────────────────────────────────────────────────┤
│ APPROACH: NORMALIZATION + UNORDERED_MAP                  │
├──────────────────────────────────────────────────────────┤
│                                                          │
│ 1. SELECT THE FIRST ELEMENT                              │
│    firstVal = matrix[row][0]                             │
│                                                          │
│    Use it as a reference to normalize the current row.   │
│                                                          │
│ 2. BUILD THE NORMALIZED PATTERN                          │
│    Same as firstVal      → 'M'                           │
│    Different from it     → 'N'                           │
│                                                          │
│    Example:                                              │
│    0101 → MNMN                                           │
│    1010 → MNMN                                           │
│                                                          │
│    Identical and complementary rows get the same         │
│    normalized pattern.                                   │
│                                                          │
│ 3. COUNT USING HASH MAP                                  │
│    ump[pattern]++                                        │
│                                                          │
│    Groups rows that can become uniform together          │
│    using the same column flips.                          │
│                                                          │
│ 4. FIND MAXIMUM FREQUENCY                                │
│    maxRows = max(maxRows, it.second)                     │
│                                                          │
│ 5. RETURN maxRows                                        │
│                                                          │
├──────────────────────────────────────────────────────────┤
│ KEY IDEA:                                                │
│ Normalize each row relative to its first element.        │
│ Complementary rows become identical patterns.            │
│ The largest frequency gives the answer.                  │
├──────────────────────────────────────────────────────────┤
│ TIME:  O(n × m) average                                  │
│ SPACE: O(n × m)                                          │
├──────────────────────────────────────────────────────────┤
│ REMEMBER:                                                │
│ SAME VALUE → M                                           │
│ DIFFERENT VALUE → N                                      │
│ SAME PATTERN → SAME COMPATIBLE GROUP                     │
└──────────────────────────────────────────────────────────┘

*/
