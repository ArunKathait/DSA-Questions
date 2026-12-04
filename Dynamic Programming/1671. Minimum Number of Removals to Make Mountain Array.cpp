
class Solution {// Time: O(n²)                             Space: O(n)
public:
    int minimumMountainRemovals(vector<int>& nums) {
        int n = nums.size();

        // LIS[i] stores the length of the Longest Increasing
        // Subsequence ending at index i.
        // Initially, every element itself forms an LIS of length 1.
        vector<int>LIS(n,1);

        // Calculate LIS from left to right
        for(int i=1;i<n;i++)
        {
            for(int j=0;j<i;j++)
            {
                // If previous element is smaller than current element,
                // we can extend the increasing subsequence.
                if(nums[j] < nums[i])
                {
                    LIS[i] = max(LIS[i],LIS[j] + 1);
                }
            }
        }

        // LDS[i] stores the length of the Longest Decreasing
        // Subsequence starting at index i.
        // Initially, every element itself forms an LDS of length 1.
        vector<int>LDS(n,1);

        // Calculate LDS from right to left
        for(int i=n-2;i>=0;i--)
        {
            for(int j=i+1;j<n;j++)
            {
                // If current element is greater than the next element,
                // we can extend the decreasing subsequence.
                if(nums[i] > nums[j])
                {
                    LDS[i] = max(LDS[i],LDS[j] + 1); 
                }
            }
        }

        // Initially, assume we need to remove all n elements.
        int minRemoval = n;

        // Try every index as a possible mountain peak
        for(int i=0;i<n;i++)
        {
            // A valid mountain peak must have:
            // At least one increasing element on the left
            // At least one decreasing element on the right.
            if(LIS[i] > 1 && LDS[i] > 1)
            {
                // Elements on the left side = i + 1
                // Keep LIS[i] elements and remove the remaining ones.
                int leftRemoval = (i + 1) - LIS[i];

                // Elements on the right side = n - i
                // Keep LDS[i] elements and remove the remaining ones.
                int rightRemoval = (n - i) - LDS[i];

                // Calculate total removals for this mountain peak
                // and update the minimum answer.
                minRemoval = min(minRemoval,leftRemoval + rightRemoval);
            }
        }

        // Return the minimum number of removals required
        return minRemoval;
    }
};

/*

┌────────────────────────────────────────────────┐
│ Minimum Mountain Removals (LC 1671)            │
├────────────────────────────────────────────────┤
│ Approach: LIS + LDS (Bottom-Up DP)             │
│                                                │
│ Key Idea:                                      │
│ Find the longest increasing subsequence        │
│ ending at each index (LIS) and the longest     │
│ decreasing subsequence starting at each        │
│ index (LDS).                                   │
│                                                │
│ DP States:                                     │
│ LIS[i] = Increasing subsequence ending at i    │
│ LDS[i] = Decreasing subsequence starting at i  │
│                                                │
│ Valid Mountain Peak:                           │
│ LIS[i] > 1 && LDS[i] > 1                       │
│                                                │
│ Minimum Removals:                              │
│ n - LIS[i] - LDS[i] + 1                        │
│                                                │
│ Answer: Minimum removals among all valid peaks │
│                                                │
│ Time Complexity: O(n²)                         │
│ Space Complexity: O(n)                         │
│ Extra Space: O(n)                              │
└────────────────────────────────────────────────┘

*/
