*******************************************APPROACH 1st(DFS)**************************************************************

class Solution {// Time Complexity: O(N × M)                   Auxiliary Space: O(N × M)
public:
    int dfs(int row, int col, int n, int m, vector<vector<int>>& grid)
    {
        // Base case:
        // Return 0 if we go outside the grid
        // or if the current cell is water (0).
        if(row < 0 || col < 0 || row >= n || col >= m || grid[row][col] == 0)
        {
            return 0;
        }

        // Mark the current land cell as visited.
        // This prevents visiting the same cell again.
        grid[row][col] = 0;

        // Count the current cell in the island area.
        int area = 1;

        // These arrays represent movement in four directions:
        // Up, Right, Down, Left.
        vector<int> delRow = {-1, 0, 1, 0};
        vector<int> delCol = {0, 1, 0, -1};

        // Explore all four neighbouring cells.
        for(int k = 0; k < 4; k++)
        {
            int newRow = row + delRow[k];
            int newCol = col + delCol[k];

            // Recursively explore the neighbouring land cells.
            // Add their contribution to the current island area.
            area += dfs(newRow, newCol, n, m, grid);
        }

        // Return the total area of the connected island.
        return area;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {

        int n = grid.size();
        int m = grid[0].size();

        // Stores the maximum island area found so far.
        int ans = 0;

        // Traverse every cell of the grid.
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < m; j++)
            {
                // If we find an unvisited land cell,
                // it means we have found a new island.
                if(grid[i][j] == 1)
                {
                    // DFS explores the complete connected island
                    // and returns its total area.
                    int area = dfs(i, j, n, m, grid);

                    // Update the maximum island area.
                    ans = max(ans, area);
                }
            }
        }

        // Return the maximum area among all islands.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│              MAX AREA OF ISLAND                  │
├──────────────────────────────────────────────────┤
│ Problem: Find the largest connected group of 1s  │
│          in a binary grid (4 directions).        │
├──────────────────────────────────────────────────┤
│ Approach: DFS + Connected Components             │
├──────────────────────────────────────────────────┤
│ Logic:                                           │
│ 1. Traverse every cell in the grid.              │
│ 2. If grid[i][j] == 1, start DFS.                │
│ 3. Mark visited cell as 0 to avoid revisiting.   │
│ 4. Initialize area = 1 for current cell.         │
│ 5. Explore Up, Right, Down and Left recursively. │
│ 6. Add neighbouring DFS areas to current area.   │
│ 7. Update ans = max(ans, area).                  │
├──────────────────────────────────────────────────┤
│ Important:                                       │
│ grid[row][col] = 0  → Mark visited               │
│ area = 1            → Count current cell         │
│ area += dfs(...)    → Count connected cells      │
│ ans = max(...)      → Maximum island area        │
├──────────────────────────────────────────────────┤
│ Time Complexity:       O(N × M)                  │
│ Auxiliary Space:       O(N × M)                  │
├──────────────────────────────────────────────────┤
│ Pattern: DFS on Grid → Connected Components      │
│          → Component Size                        │
└──────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(BFS)********************************************************

class Solution {// Time Complexity: O(N × M)                               Auxiliary Space: O(N × M)
public:

    // Checks whether the current cell is valid:
    // 1. Row and column should be within grid boundaries.
    // 2. The cell should contain land (1).
    bool isValid(int row, int col, int n, int m, vector<vector<int>>& grid)
    {
        if(row < 0 || col < 0 || row >= n || col >= m || grid[row][col] == 0)
        {
            return false;
        }

        return true;
    }

    // BFS explores all connected land cells
    // and returns the total area of the island.
    int bfs(int row, int col, int n, int m, vector<vector<int>>& grid)
    {
        // Queue stores the coordinates of cells to be explored.
        queue<pair<int,int>> q;

        // Insert the starting land cell into the queue.
        q.push({row, col});

        // Mark the starting cell as visited.
        // Changing 1 to 0 prevents revisiting it.
        grid[row][col] = 0;

        // These arrays represent four possible directions:
        // Up, Right, Down and Left.
        vector<int> delRow = {-1, 0, 1, 0};
        vector<int> delCol = {0, 1, 0, -1};

        // Count the starting cell in the island area.
        int area = 1;

        // Continue BFS until all connected land cells are explored.
        while(!q.empty())
        {
            // Get the front cell from the queue.
            auto front = q.front();
            q.pop();

            // Extract the row and column of the current cell.
            int row = front.first;
            int col = front.second;

            // Explore all four neighbouring cells.
            for(int k = 0; k < 4; k++)
            {
                int newRow = row + delRow[k];
                int newCol = col + delCol[k];

                // Check whether the neighbouring cell is:
                // 1. Inside the grid.
                // 2. A land cell (1).
                if(isValid(newRow, newCol, n, m, grid))
                {
                    // Add the valid neighbouring cell to the queue.
                    q.push({newRow, newCol});

                    // Mark it as visited immediately.
                    // This prevents duplicate insertion into the queue.
                    grid[newRow][newCol] = 0;

                    // Increase the island area by one.
                    area++;
                }
            }
        }

        // Return the total number of connected land cells.
        return area;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        // Stores the maximum island area found so far.
        int ans = 0;

        // Traverse every cell in the grid.
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < m; j++)
            {
                // If an unvisited land cell is found,
                // it means we have discovered a new island.
                if(grid[i][j] == 1)
                {
                    // BFS explores the complete island
                    // and returns its total area.
                    int area = bfs(i, j, n, m, grid);

                    // Update the maximum island area.
                    ans = max(ans, area);
                }
            }
        }

        // Return the maximum area among all islands.
        return ans;
    }
};

/*

┌─────────────────────────────────────────────┐
│             MAX AREA OF ISLAND              │
│                 BFS APPROACH                │
├─────────────────────────────────────────────┤
│ Approach: BFS + Connected Components        │
├─────────────────────────────────────────────┤
│ 1. Traverse every cell of the grid.         │
│ 2. If grid[i][j] == 1, start BFS.           │
│ 3. Push starting cell into the queue.       │
│ 4. Mark starting cell as visited (0).       │
│ 5. Initialize area = 1.                     │
│ 6. Run BFS until queue becomes empty.       │
│ 7. Explore all 4 neighbouring directions.   │
│ 8. Check valid boundaries and land (1).     │
│ 9. Push valid neighbour into queue.         │
│ 10. Mark it visited immediately (0).        │ 
│ 11. Increment area for every new cell.      │
│ 12. Return area and update maximum answer.  │
├─────────────────────────────────────────────┤
│ isValid() → Checks boundaries and land      │
│ Queue     → Stores cells to explore         │
│ area++    → Counts newly discovered land    │
│ grid = 0  → Marks cell as visited           │
├─────────────────────────────────────────────┤
│ Time Complexity:       O(N × M)             │
│ Auxiliary Space:       O(N × M)             │
│                                             │
│ Pattern: BFS on Grid → Connected            │
│          Components → Component Size        │
└─────────────────────────────────────────────┘

*/
