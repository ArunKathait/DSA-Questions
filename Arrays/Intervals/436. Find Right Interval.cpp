
class Solution {// TIME : O(n log n)                         SPACE : O(n)
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {

        int n = intervals.size();

        // Store {starting point, original index} of every interval
        vector<pair<int,int>> startPoints;

        for(int i = 0; i < n; i++)
        {
            int start = intervals[i][0];

            // Store the starting point along with its original index
            startPoints.push_back({start, i});
        }

        // Sort intervals based on their starting points
        sort(startPoints.begin(), startPoints.end());

        // Initially, assume no right interval exists for every interval
        vector<int> ans(n, -1);

        // Find the right interval for each original interval
        for(int i = 0; i < n; i++)
        {
            // Ending point of the current interval
            int end = intervals[i][1];

            // Find the smallest starting point >= current interval's ending point
            auto it = lower_bound(startPoints.begin(),startPoints.end(),make_pair(end,0));

            // Check whether a valid right interval exists
            if(it != startPoints.end())
            {
                // Store the original index of the right interval
                ans[i] = it->second;
            }
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│              FIND RIGHT INTERVAL (LC 436)                │
├──────────────────────────────────────────────────────────┤
│ APPROACH: SORTING + BINARY SEARCH                        │
├──────────────────────────────────────────────────────────┤
│ PROBLEM:                                                 │
│ For every interval [start, end], find another interval   │
│ whose starting point is >= current ending point.         │
│ If multiple intervals qualify, choose the one with the   │
│ SMALLEST starting point. Return its ORIGINAL INDEX.      │
├──────────────────────────────────────────────────────────┤
│ STEP 1: STORE STARTING POINTS + ORIGINAL INDEX           │
│                                                          │
│ startPoints.push_back({start, i});                       │
│                                                          │
│ Store {starting point, original index} because we need   │
│ the original index in the final answer.                  │
│                                                          │
│ Example:                                                 │
│ intervals = {{3,4}, {2,3}, {1,2}}                        │
│ startPoints = {{3,0}, {2,1}, {1,2}}                      │
├──────────────────────────────────────────────────────────┤
│ STEP 2: SORT                                             │
│                                                          │
│ sort(startPoints.begin(), startPoints.end());            │
│                                                          │
│ After sorting:                                           │
│ {{1,2}, {2,1}, {3,0}}                                    │
│                                                          │
│ Starting points are now in ascending order, so we can    │
│ efficiently apply binary search.                         │
├──────────────────────────────────────────────────────────┤
│ STEP 3: TAKE CURRENT INTERVAL'S ENDING POINT             │
│                                                          │
│ int end = intervals[i][1];                               │
│                                                          │
│ We use END as the target because the next interval must  │
│ start at or after the current interval ends.             │
├──────────────────────────────────────────────────────────┤
│ STEP 4: APPLY LOWER_BOUND()                              │
│                                                          │
│ lower_bound(startPoints.begin(), startPoints.end(),      │
│             make_pair(end, 0));                          │
│                                                          │
│ lower_bound() finds the FIRST starting point >= end.     │
│                                                          │
│ Example: end = 2                                         │
│ Sorted: {{1,2}, {2,1}, {3,0}}                            │
│                                                          │
│ It finds {2,1}, because 2 is the smallest valid start.   │
│ We don't need to check the remaining elements.           │
├──────────────────────────────────────────────────────────┤
│ STEP 5: GET ORIGINAL INDEX                               │
│                                                          │
│ if(it != startPoints.end())                              │
│     ans[i] = it->second;                                 │
│                                                          │
│ it->first  = Starting point of the right interval        │
│ it->second = Original index of the right interval        │
│                                                          │
│ If iterator reaches end(), no valid interval exists,     │
│ so the answer remains -1.                                │
├──────────────────────────────────────────────────────────┤
│ DRY RUN                                                  │
│                                                          │
│ Current       End       Found pair       Answer          │
│ [3,4]          4           None            -1            │
│ [2,3]          3          {3,0}             0            │
│ [1,2]          2          {2,1}             1            │
│                                                          │
│ Final Answer = {-1, 0, 1}                                │
├──────────────────────────────────────────────────────────┤
│ KEY OBSERVATIONS                                         │
│                                                          │
│ • Sort by starting points, not ending points.            │
│ • Search using the current interval's ending point.      │
│ • lower_bound() finds the smallest valid starting point. │
│ • it->second gives the original index, not the start.    │
│ • Equal starting and ending points are also valid.       │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY                                               │
│                                                          │
│ Sorting                  : O(n log n)                    │
│ n Binary Searches        : O(n log n)                    │
│ TOTAL TIME               : O(n log n)                    │
│ EXTRA SPACE              : O(n)                          │
├──────────────────────────────────────────────────────────┤
│ INTERVIEW ONE-LINER                                      │
│ Sort all intervals by starting point, then for each      │
│ interval use lower_bound() on its ending point to find   │
│ the smallest valid starting point and return its         │
│ original index.                                          │
└──────────────────────────────────────────────────────────┘

*/ 
