***********************************************APPROACH 1st(MEMOIZATION)****************************************************

class Solution {// Time: O(n log n)                                          Space: O(n)
public:
    int solve(int index, int n, vector<vector<int>>& jobs, vector<int>& dp)
    {
        // Base case: No jobs are left to process
        // So, no more profit can be earned
        if(index >= n)
        {
            return 0;
        }

        // If we have already calculated the maximum profit
        // from this index, return the stored answer
        if(dp[index] != -1)
        {
            return dp[index];
        }

        // FIND NEXT COMPATIBLE JOB:
        // If we take the current job, we cannot take overlapping jobs.
        // So, find the first job whose start time >= current job's end time.
        //
        // jobs[index][1] = current job's end time
        // {endTime, 0, 0} = binary search comparison target
        //
        // lower_bound returns an iterator to the first compatible job.
        // Subtract jobs.begin() to get its index.

        int nextIndex = lower_bound(jobs.begin() + index + 1,jobs.end(),vector<int>{jobs[index][1], 0, 0}) - jobs.begin();

        // CHOICE 1: TAKE CURRENT JOB
        // Earn the current job's profit.
        // Then move directly to the next compatible job.
        int take = jobs[index][2] + solve(nextIndex, n, jobs, dp);

        // CHOICE 2: SKIP CURRENT JOB
        // Do not earn its profit.
        // Simply move to the next job.
        int skip = solve(index + 1, n, jobs, dp);

        // Store the maximum profit from both choices.
        // This avoids recalculating the same index again.
        return dp[index] = max(take, skip);
    }

    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit)
    {
        int n = startTime.size();

        // Store all jobs together:
        // jobs[i][0] = start time
        // jobs[i][1] = end time
        // jobs[i][2] = profit
        vector<vector<int>> jobs;

        for(int i = 0; i < n; i++)
        {
            jobs.push_back({startTime[i], endTime[i], profit[i]});
        }

        // Sort jobs according to starting time.
        // This is necessary for applying binary search.
        sort(jobs.begin(), jobs.end());

        // dp[i] stores the maximum profit obtainable
        // by considering jobs from index i onwards.
        // Initially -1 means the state is not calculated.
        vector<int> dp(n + 1, -1);

        // Start from the first job.
        // Find the maximum possible profit.
        return solve(0, n, jobs, dp);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       MAXIMUM PROFIT IN JOB SCHEDULING (LC 1235)     │
├──────────────────────────────────────────────────────┤
│ DP State: index                                      │
│                                                      │
│ solve(index) = Maximum profit we can earn by         │
│ considering jobs from index to n-1.                  │
│                                                      │
│ JOBS STORAGE:                                        │
│ jobs[i] = {startTime, endTime, profit}               │
│ Sort jobs by starting time so Binary Search works.   │
│                                                      │
│ TWO CHOICES AT EVERY INDEX:                          │
│                                                      │
│ 1. TAKE CURRENT JOB:                                 │
│    - Select current job and earn its profit.         │
│    - Check its ending time.                          │
│    - Find the next non-overlapping job using         │
│      lower_bound().                                  │
│    - Continue recursion from nextIndex.              │
│                                                      │
│    take = jobs[index][2] + solve(nextIndex)          │
│                                                      │
│ 2. SKIP CURRENT JOB:                                 │
│    - Reject current job.                             │
│    - Move to the next index.                         │
│    - No profit is earned from current job.           │
│                                                      │
│    skip = solve(index + 1)                           │
│                                                      │
│ NEXT COMPATIBLE JOB (BINARY SEARCH):                 │
│    Find the first job whose startTime >=             │
│    current job's endTime.                            │
│                                                      │
│    lower_bound(jobs[index][1])                       │
│    Jobs starting exactly at endTime are allowed.     │
│                                                      │
│ DP TRANSITION:                                       │
│    dp[index] = max(take, skip)                       │
│                                                      │
│    Store the maximum profit in dp[index] so          │
│    the same index is not calculated again.           │
│                                                      │
│ BASE CASE:                                           │
│    index >= n → return 0 (no jobs remaining).        │
│                                                      │
│ INITIALIZATION:                                      │
│    dp.assign(n, -1)                                  │
│    Answer = solve(0)                                 │
├──────────────────────────────────────────────────────┤
│ TIME COMPLEXITY:                                     │
│ Sorting             = O(n log n)                     │
│ DP states           = O(n)                           │
│ Binary Search/state = O(log n)                       │
│ Total               = O(n log n)                     │
│                                                      │
│ SPACE COMPLEXITY:                                    │
│ DP Array            = O(n)                           │
│ Recursion Stack     = O(n)                           │
│ Total               = O(n)                           │
├──────────────────────────────────────────────────────┤
│ KEY IDEA:                                            │
│ Take → Earn profit + jump to next compatible job.    │
│ Skip → Move to the next job.                         │
│ Choose whichever gives maximum profit.               │
└──────────────────────────────────────────────────────┘

*/

**********************************************APPROACH 2nd(TABULATION)**************************************************

class Solution {// TIME:  O(n log n)                                SPACE: O(n) 
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();

        // Store each job as:
        // {start time, end time, profit}
        vector<vector<int>> jobs;

        for(int i = 0; i < n; i++)
        {
            jobs.push_back({startTime[i],endTime[i],profit[i]});
        }

        // Sort jobs based on starting time.
        // This helps us find the next compatible job using binary search.
        sort(jobs.begin(), jobs.end());

        // dp[i] = Maximum profit we can earn
        // by considering jobs from index i to n-1.
        //
        // dp[n] = 0 because no jobs are left to process.
        vector<int> dp(n + 1, 0);

        // Bottom-up DP:
        // We move from right to left because
        // dp[i] depends on dp[i+1] and dp[nextIndex],
        // which must already be calculated.
        for(int i = n - 1; i >= 0; i--)
        {
            // Find the first job whose starting time
            // is greater than or equal to the current job's ending time.
            //
            // jobs[i][1] = ending time of current job.
            //
            // We start searching from i+1 because
            // we need a job that comes after the current job.
            //
            // {jobs[i][1], 0, 0} is the target used by lower_bound.
            // Since jobs are sorted lexicographically,
            // it finds the first job with start time >= current end time.
            //
            // lower_bound returns an iterator.
            // Subtracting jobs.begin() gives its array index.
            int nextIndex = lower_bound(jobs.begin() + i + 1,jobs.end(),vector<int>{jobs[i][1], 0, 0}) - jobs.begin();

            // OPTION 1: SKIP the current job.
            // We earn nothing from this job.
            // So we take the best profit from the next index.
            int skip = dp[i + 1];

            // OPTION 2: TAKE the current job.
            // Earn the current job's profit.
            // Then add the maximum profit from the next
            // non-overlapping job onwards.
            int take = jobs[i][2] + dp[nextIndex];

            // Choose whichever option gives maximum profit.
            dp[i] = max(take, skip);
        }

        // dp[0] contains the maximum profit
        // when we are allowed to consider all jobs.
        return dp[0];
    }
};

/*

┌────────────────────────────────────────────────────────────┐
│          MAXIMUM PROFIT IN JOB SCHEDULING (LC 1235)        │
├────────────────────────────────────────────────────────────┤
│ PATTERN:                                                   │
│ DP + Sorting + Binary Search                               │
│                                                            │
│ PROBLEM:                                                   │
│ Select non-overlapping jobs to earn maximum profit.        │
│ A job starting exactly when another ends is allowed.       │
│                                                            │
│ 1. STORE JOBS:                                             │
│    jobs[i] = {startTime, endTime, profit}                  │
│                                                            │
│    Combine all three arrays into one 2D vector.            │
│    Sort jobs by starting time so binary search works.      │
│                                                            │
│ 2. DP STATE:                                               │
│    dp[i] = Maximum profit obtainable from jobs             │
│             starting at index i until the last job.        │
│                                                            │
│    Example:                                                │
│    dp[0] = Best profit considering all jobs.               │
│    dp[2] = Best profit considering jobs from index 2.      │
│                                                            │
│ 3. BASE CASE:                                              │
│    dp[n] = 0                                               │
│                                                            │
│    When index reaches n, no jobs are left,                 │
│    so there is no additional profit.                       │
│                                                            │
│ 4. FIND NEXT COMPATIBLE JOB:                               │
│    nextIndex = lower_bound(..., {endTime, 0, 0})           │
│                                                            │
│    Find the first job whose starting time is               │
│    >= current job's ending time.                           │
│                                                            │
│    Why?                                                    │
│    Because we cannot select overlapping jobs.              │
│                                                            │
│    Example:                                                │
│    Current job = {1, 3, 50}                                │
│    Its end time = 3                                        │
│    Next compatible job = {3, 5, 40}                        │
│    So nextIndex = 2.                                       │
│                                                            │
│ 5. TWO CHOICES FOR EVERY JOB:                              │
│                                                            │
│    TAKE:                                                   │
│    take = current job's profit + dp[nextIndex]             │
│                                                            │
│    Select the current job, earn its profit,                │
│    then jump to the next non-overlapping job.              │
│                                                            │
│    SKIP:                                                   │
│    skip = dp[i + 1]                                        │
│                                                            │
│    Ignore the current job and move to the                  │
│    immediately next job.                                   │
│                                                            │
│ 6. DP TRANSITION:                                          │
│    dp[i] = max(take, skip)                                 │
│                                                            │
│    Compare both choices and store the one                  │
│    that gives maximum profit.                              │
│                                                            │
│ 7. ITERATION ORDER:                                        │
│    i = n-1 to 0 (Right to Left)                            │
│                                                            │
│    Because dp[i] depends on dp[i+1] and                    │
│    dp[nextIndex], both of which are already calculated.    │
│                                                            │
│ 8. FINAL ANSWER:                                           │
│    dp[0]                                                   │
│                                                            │
│    It represents the maximum profit when                   │
│    we consider all available jobs.                         │
├────────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                                │
│                                                            │
│ Sorting:        O(n log n)                                 │
│ DP iterations:  O(n)                                       │
│ Binary search:  O(log n) per iteration                     │
│                                                            │
│ TOTAL TIME:     O(n log n)                                 │
│ SPACE:          O(n) for jobs and DP array                 │
├────────────────────────────────────────────────────────────┤
│ KEY DIFFERENCE FROM NORMAL TAKE/SKIP DP:                   │
│                                                            │
│ TAKE → Jump to nextIndex (skip overlapping jobs).          │
│ SKIP → Move to i+1 (consider the next job).                │
│                                                            │
│ Remember: TAKE = Profit + future compatible DP             │
│           SKIP = Future DP without current job             │
└────────────────────────────────────────────────────────────┘


Core Logic to Remember : 

Sort jobs by start time
        |
        v
    solve(index)
        |
     /     \
    v       v
  TAKE     SKIP
    |       |
Find next   index + 1
compatible
    |       |
    v       v
Profit +   solve()
solve()
     \     /
      v   v
    MAX(TAKE, SKIP)
        |
        v
     Store in DP
     
*/
