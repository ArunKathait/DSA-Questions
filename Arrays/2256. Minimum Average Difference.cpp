
class Solution {// Time Complexity: O(n)                        Auxiliary Space: O(1)
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        // Calculate the sum of all elements.
        // This will help us calculate the right subarray sum
        // without maintaining a separate suffix sum array.
        long long totalSum = 0;

        for(auto &num : nums)
        {
            totalSum += num;
        }

        // leftSum stores the sum of elements from index 0 to i.
        long long leftSum = 0;

        // rightSum stores the sum of elements from index i+1 to n-1.
        long long rightSum = 0;

        // Stores the minimum average difference found so far.
        long long ans = INT_MAX;

        // Stores the index where the minimum average difference occurs.
        int index = -1;

        // Consider every index as a possible splitting point.
        for(int i = 0; i < n; i++)
        {
            // Include the current element in the left subarray.
            leftSum += nums[i];

            // Right subarray sum = Total sum - Left subarray sum.
            rightSum = totalSum - leftSum;

            // Number of elements in the left subarray.
            // Left subarray contains elements from index 0 to i.
            int n1 = i + 1;

            // Number of elements in the right subarray.
            // Right subarray contains elements from index i+1 to n-1.
            int n2 = n - n1;

            // Calculate the average of the left subarray.
            // Integer division is used as required by the problem.
            long long leftAverage = leftSum / n1;

            // Calculate the average of the right subarray.
            // If i is the last index, the right subarray is empty,
            // so its average is considered 0.
            long long rightAverage = (i == n - 1) ? 0 : rightSum / n2;

            // Calculate the absolute difference between both averages.
            int diff = abs(leftAverage - rightAverage);

            // Update the minimum difference and its corresponding index.
            // Using < instead of <= ensures the smallest index is retained
            // when multiple indices have the same minimum difference.
            if(diff < ans)
            {
                ans = diff;
                index = i;
            }
        }

        // Return the index having the minimum average difference.
        return index;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Minimum Average Difference          │
├──────────────────────────────────────────────┤
│ • Approach: Prefix Sum + Total Sum           │
│                                              │
│ • Key Idea:                                  │
│   Calculate totalSum once.                   │
│   Maintain running leftSum.                  │
│   rightSum = totalSum - leftSum.             │
│                                              │
│   leftAverage = leftSum / (i + 1).           │
│   rightAverage = rightSum / (n - i - 1).     │
│   Handle empty right subarray as 0.          │
│                                              │
│   Calculate absolute difference and          │
│   update minimum difference and index.       │
│                                              │
│ • Pattern: Prefix Sum + Running Sum          │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n)                │
│ • Auxiliary Space:       O(1)                │
└──────────────────────────────────────────────┘

*/
