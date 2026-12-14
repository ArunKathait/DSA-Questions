
class Solution {// Time Complexity:  O(N * M)                Space Complexity: O(1)
public:
    // Counts all inverted pyramids in the given grid.
    int countInvertedPyramids(vector<vector<int>> grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        int ans = 0;

        // Start from row 1 because row 0 cannot form
        // an inverted pyramid of height >= 2.
        for(int row = 1; row < n; row++)
        {
            // Skip the first and last columns because
            // we need upper-left and upper-right neighbors.
            for(int col = 1; col < m - 1; col++)
            {
                // Both the current cell and the cell directly
                // above must contain 1 to form a pyramid.
                if(grid[row][col] && grid[row - 1][col])
                {
                    // Get the DP values of the upper-left
                    // and upper-right diagonal neighbors.
                    int topLeft = grid[row - 1][col - 1];
                    int topRight = grid[row - 1][col + 1];

                    // DP Transition:
                    // The maximum height of the inverted pyramid
                    // depends on the smaller of the two diagonal
                    // heights because both sides must be valid.
                    grid[row][col] = min(topLeft, topRight) + 1;

                    // Current cell now stores the maximum
                    // possible inverted pyramid height.
                    int height = grid[row][col];

                    // A pyramid of height H contributes H - 1
                    // additional pyramids (excluding height 1).
                    ans += (height - 1);
                }
            }
        }

        return ans;
    }

    int countPyramids(vector<vector<int>>& grid)
    {
        int ans = 0;

        // First pass:
        // Count all inverted pyramids in the original grid.
        ans += countInvertedPyramids(grid);

        // Reverse the rows of the grid.
        // This makes the original normal pyramids appear
        // as inverted pyramids.
        reverse(grid.begin(), grid.end());

        // Second pass:
        // Count the original normal pyramids using
        // the same inverted pyramid DP logic.
        ans += countInvertedPyramids(grid);

        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│ Problem: Count Fertile Pyramids in a Land          │
│ Approach: Dynamic Programming (In-place)           │
├────────────────────────────────────────────────────┤
│ Key Idea:                                          │
│ • Each cell stores the maximum pyramid height      │
│   that can be formed with that cell as the base.   │
│ • First count all inverted pyramids.               │
│ • Reverse the grid vertically to count normal      │
│   pyramids using the same DP function.             │
│                                                    │
│ Logic:                                             │
│ 1. Start from row 1 because the first row cannot   │
│    form a pyramid of height >= 2.                  │
│ 2. Skip first and last columns because diagonal    │
│    neighbors are required.                         │
│ 3. Check whether current cell and top cell are 1.  │
│ 4. Get DP values from top-left and top-right.      │
│ 5. Take minimum of both diagonal values because    │
│    both sides must support the pyramid.            │
│ 6. Add 1 to include the current row and update     │
│    the current cell's maximum pyramid height.      │
│ 7. Add (height - 1) because height 1 is just a     │
│    single cell, not a valid pyramid.               │
│ 8. Reverse the grid and repeat to count pyramids   │
│    in the opposite direction.                      │
├────────────────────────────────────────────────────┤
│ DP Transition:                                     │
│ grid[row][col] = min(topLeft, topRight) + 1        │
│                                                    │
│ Counting:                                          │
│ ans += (height - 1)                                │
│                                                    │
│ Example:                                           │
│ height = 3  ->  2 pyramids (height 2 and 3)        │
│ height = 2  ->  1 pyramid  (height 2)              │
│ height = 1  ->  0 pyramids                         │
├────────────────────────────────────────────────────┤
│ Time Complexity:  O(N * M)                         │
│ Space Complexity: O(1) Auxiliary                   │
│                                                    │
│ Note: DP modifies the original grid in-place.      │
└────────────────────────────────────────────────────┘

*/
