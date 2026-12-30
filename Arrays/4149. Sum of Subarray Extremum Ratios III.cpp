
class Solution {// Time:  O(N)                            Space: O(1)
public:
    long long extremumRatioSum(vector<int>& nums) {
        int n = nums.size();

        // Every single-element subarray has an extremum ratio of 1.
        long long ans = n;

        // Tracks the length of the current consecutive equal-element group.
        int consecutiveCount = 1;

        for(int i = 1; i < n; i++)
        {
            if(nums[i] == nums[i - 1])
            {
                // Add all equal-element subarrays ending at index i.
                ans += consecutiveCount;

                consecutiveCount++;
            }
            else
            {
                // Start a new consecutive group.
                consecutiveCount = 1;
            }
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       SUM OF SUBARRAY EXTREMUM RATIOS III                │
├──────────────────────────────────────────────────────────┤
│ APPROACH: Greedy + Consecutive Counting                  │
├──────────────────────────────────────────────────────────┤
│ KEY OBSERVATION:                                         │
│ Extremum Ratio = floor(minimum / maximum)                │
│                                                          │
│ • All elements equal → Ratio = 1                         │
│ • Elements not equal → Ratio = 0                         │
│                                                          │
│ Therefore, count subarrays containing only equal         │
│ elements.                                                │
├──────────────────────────────────────────────────────────┤
│ VARIABLES:                                               │
│ totalSum        → Total sum of extremum ratios.          │
│ consecutiveCount → Length of current equal-element group.│
│ i               → Current array index.                   │
├──────────────────────────────────────────────────────────┤
│ INITIALIZATION:                                          │
│ totalSum = n                                             │
│ → Every single-element subarray contributes 1.           │
│                                                          │
│ consecutiveCount = 1                                     │
│ → Initially, the current group contains one element.     │
├──────────────────────────────────────────────────────────┤
│ MAIN LOGIC:                                              │
│                                                          │
│ if(nums[i] == nums[i-1])                                 │
│ {                                                        │
│     totalSum += consecutiveCount;                        │
│     consecutiveCount++;                                  │
│ }                                                        │
│ else                                                     │
│ {                                                        │
│     consecutiveCount = 1;                                │
│ }                                                        │
├──────────────────────────────────────────────────────────┤
│ WHY ADD consecutiveCount?                                │
│                                                          │
│ Example: [2, 2, 2]                                       │
│                                                          │
│ At index 1:                                              │
│ New subarrays = [2,2]                                    │
│ Add 1                                                    │
│                                                          │
│ At index 2:                                              │
│ New subarrays = [2,2], [2,2,2]                           │
│ Add 2                                                    │
│                                                          │
│ Total = 3 single-element + 1 + 2 = 6                     │
├──────────────────────────────────────────────────────────┤
│ EXAMPLE: nums = [1,1,1,2,2]                              │
│                                                          │
│ Single elements = 5                                      │
│ Group [1,1,1] contributes 3 additional subarrays.        │
│ Group [2,2] contributes 1 additional subarray.           │
│                                                          │
│ Answer = 5 + 3 + 1 = 9                                   │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│ Time:  O(N) – Single traversal of the array.             │
│ Space: O(1) – Only two extra variables.                  │
├──────────────────────────────────────────────────────────┤
│ KEY INTUITION:                                           │
│ Every element contributes one single-element subarray.   │
│ For consecutive equal elements, add the length of the    │
│ previous equal group to count newly formed subarrays.    │
│ Reset the count whenever consecutive elements differ.    │
└──────────────────────────────────────────────────────────┘

*/
