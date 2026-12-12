
class Solution {// TC ---> O(N)                            SC ---> O(1)
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();

        // Stores the largest absolute value found so far.
        long long firstMax = INT_MIN;

        // Stores the second largest absolute value found so far.
        long long secondMax = INT_MIN;

        // Traverse the array to find the two largest absolute values.
        for(int i = 0; i < n; i++)
        {
            // Convert the current element into its absolute value.
            int absVal = abs(nums[i]);

            // If the current absolute value is greater than the largest value,
            // update both firstMax and secondMax.
            if(absVal > firstMax)
            {
                // Previous largest becomes the second largest.
                secondMax = firstMax;

                // Current value becomes the new largest.
                firstMax = absVal;
            }

            // If the current value is not the largest but is greater
            // than the second largest, update secondMax.
            else if(absVal > secondMax)
            {
                secondMax = absVal;
            }
        }

        // Multiply the two largest absolute values and multiply by 100000.
        return firstMax * secondMax * 100000;
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Problem: Maximum Product                         │
│ Approach: Greedy (Single Traversal)              │
├──────────────────────────────────────────────────┤
│ Key Idea:                                        │
│ • Find the two largest absolute values in array. │
│ • firstMax stores the largest value found so far.│
│ • secondMax stores the second largest value.     │
│                                                  │
│ Logic:                                           │
│ • If absVal > firstMax:                          │
│      secondMax = firstMax                        │
│      firstMax = absVal                           │
│ • Else if absVal > secondMax:                    │
│      secondMax = absVal                          │
│                                                  │
│ • Multiply both maximum values by 100000.        │
│ • No sorting required; process each element once.│
├──────────────────────────────────────────────────┤
│ Time Complexity:  O(N)                           │
│ Space Complexity: O(1) Auxiliary                 │
└──────────────────────────────────────────────────┘

*/
