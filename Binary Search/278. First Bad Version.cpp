
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {// Time Complexity:  O(log N)                     Space Complexity: O(1) 
public:
    int firstBadVersion(int n) {

        // Stores the first bad version found so far.
        // Initially, we don't know the answer.
        int ans = -1;

        // Search space starts from version 1 to n.
        int low = 1;
        int high = n;

        // Continue searching while a valid search space exists.
        while(low <= high)
        {
            // Find the middle version.
            // This formula avoids integer overflow.
            int mid = low + (high - low) / 2;

            // Check whether the middle version is bad.
            if(isBadVersion(mid))
            {
                // mid is bad, so it can be our answer.
                ans = mid;

                // But there might be an earlier bad version.
                // Therefore, search in the left half.
                high = mid - 1;
            }
            else
            {
                // mid is good, so the first bad version
                // must be somewhere on the right side.
                low = mid + 1;
            }
        }

        // Return the first bad version found.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Problem: 278. First Bad Version                  │
├──────────────────────────────────────────────────┤
│ Approach: Binary Search on Answer                │
│                                                  │
│ Key Idea:                                        │
│ Find the FIRST bad version using binary search.  │
│                                                  │
│ 1. low = 1, high = n                             │
│ 2. Calculate mid = low + (high-low)/2            │
│ 3. Check isBadVersion(mid):                      │
│                                                  │
│    TRUE (Bad):                                   │
│    • Store mid in ans.                           │
│    • Search left: high = mid - 1                 │
│    • Earlier bad version may exist.              │
│                                                  │
│    FALSE (Good):                                 │
│    • Search right: low = mid + 1                 │
│    • First bad version must be after mid.        │
│                                                  │
│ 4. When low > high, return ans.                  │
│                                                  │
├──────────────────────────────────────────────────┤
│ Important:                                       │
│ Don't return immediately when mid is bad.        │
│ Continue searching left for the FIRST bad one.   │
│                                                  │
│ Time Complexity:  O(log N)                       │
│ Space Complexity: O(1)                           │
└──────────────────────────────────────────────────┘

*/
