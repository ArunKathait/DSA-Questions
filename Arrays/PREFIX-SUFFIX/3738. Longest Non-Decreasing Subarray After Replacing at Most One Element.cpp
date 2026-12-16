**************************************************APPROACH 1st(PREFIX + SUFFIX)***********************************************

class Solution {// Time:  O(n)                                Space: O(n)
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        // left[i] stores the length of the longest
        // non-decreasing subarray ending at index i.
        vector<int> left(n, 1);

        for(int i = 1; i < n; i++)
        {
            // If current element is >= previous element,
            // we can extend the previous non-decreasing subarray.
            if(nums[i] >= nums[i-1])
            {
                left[i] = left[i-1] + 1;
            }
        }

        // right[i] stores the length of the longest
        // non-decreasing subarray starting at index i.
        vector<int> right(n, 1);

        for(int j = n-2; j >= 0; j--)
        {
            // If current element <= next element,
            // we can extend the non-decreasing subarray towards right.
            if(nums[j] <= nums[j+1])
            {
                right[j] = right[j+1] + 1;
            }
        }

        // Case 1: Replace an element at either endpoint.
        // Take the longest existing non-decreasing subarray
        // and extend its length by one using one replacement.
        // min(n, ...) ensures that answer never exceeds array size.
        int ans = min(n, *max_element(left.begin(), left.end()) + 1);

        // Case 2: Replace an element in the middle.
        // Join the non-decreasing subarray on its left
        // with the non-decreasing subarray on its right.
        for(int i = 1; i < n-1; i++)
        {
            // We can replace nums[i] with a value between
            // nums[i-1] and nums[i+1] if this condition holds.
            if(nums[i-1] <= nums[i+1])
            {
                // left[i-1] = length of left portion
                // 1         = replaced middle element
                // right[i+1]= length of right portion
                int len = left[i-1] + 1 + right[i+1];

                // Update maximum answer.
                ans = max(ans, len);
            }
        }

        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│LONGEST NON-DECREASING SUBARRAY AFTER ONE REPLACEMENT│
├────────────────────────────────────────────────────┤
│ Approach: Prefix + Suffix DP                       │
│                                                    │
│ 1. LEFT DP                                         │
│    left[i] = Length of longest non-decreasing      │
│               subarray ending at index i.          │
│    If nums[i] >= nums[i-1], extend previous length.│
│                                                    │
│ 2. RIGHT DP                                        │
│    right[i] = Length of longest non-decreasing     │
│                subarray starting at index i.       │
│    If nums[i] <= nums[i+1], extend next length.    │
│                                                    │
│ 3. ENDPOINT REPLACEMENT                            │
│    ans = min(n, max(left) + 1)                     │
│    Extend an existing subarray by replacing one    │
│    element at its beginning or end.                │
│                                                    │
│ 4. MIDDLE REPLACEMENT                              │
│    Condition: nums[i-1] <= nums[i+1]               │
│    This allows us to replace nums[i] with a value  │
│    that connects both portions.                    │
│                                                    │
│    Combined length =                               │
│    left[i-1] + 1 + right[i+1]                      │
│                                                    │
│    left[i-1]  = Left portion length                │
│    1          = Replaced element                   │
│    right[i+1] = Right portion length               │
│                                                    │
│ 5. ANSWER                                          │
│    Update ans with the maximum possible length.    │
├────────────────────────────────────────────────────┤
│ Time Complexity:  O(n) — Three linear traversals   │
│ Space Complexity: O(n) — Two DP arrays             │
└────────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(OPTIMAL)****************************************************

class Solution {// Time Complexity:  O(n)                    Space Complexity: O(1) 
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        // Stores the length of the previous non-decreasing subarray.
        int prevSubarrayLength = 0;

        int i = 0;
        int ans = 1;

        while(i < n)
        {
            // Find the end of the current non-decreasing subarray.
            int j = i;

            while(j + 1 < n && nums[j] <= nums[j+1])
            {
                j++;
            }

            // Calculate the length of the current subarray.
            int length = j - i + 1;

            // Case 1:
            // We can replace one element immediately outside
            // the current subarray and extend its length by one.
            // The answer cannot exceed the entire array length.
            ans = max(ans, min(length + 1, n));

            // Case 2:
            // Try connecting the previous and current
            // non-decreasing subarrays using one replacement.
            if(i >= 2)
            {
                // Option 1: Replace nums[i-1].
                // Check whether nums[i-2] <= nums[i].
                // If true, we can replace nums[i-1] with a value
                // that connects the previous and current portions.
                bool changeLeft = (nums[i - 2] <= nums[i]);

                // Option 2: Replace nums[i].
                // Check whether nums[i-1] <= nums[i+1].
                // If true, we can connect the previous portion
                // with the next element of the current portion.
                bool changeCurrent = (i + 1 < n) &&
                                     (nums[i - 1] <= nums[i + 1]);

                // If either replacement is possible,
                // combine the previous and current subarray lengths.
                if(changeLeft || changeCurrent)
                {
                    ans = max(ans, prevSubarrayLength + length);
                }
            }

            // Store the current subarray length for the next iteration.
            prevSubarrayLength = length;

            // Move to the beginning of the next subarray.
            i = j + 1;
        }

        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│ LONGEST NON-DECREASING SUBARRAY                    │
│ AFTER REPLACING AT MOST ONE ELEMENT                │
├────────────────────────────────────────────────────┤
│ Approach: Greedy + Two Pointers                    │
│                                                    │
│ 1. Find non-decreasing segments:                   │
│    nums[j] <= nums[j+1]                            │
│                                                    │
│ 2. Calculate current segment length:               │
│    length = j - i + 1                              │
│                                                    │
│ 3. Endpoint Replacement:                           │
│    ans = max(ans, min(length + 1, n))              │
│    Extend the current segment by replacing         │
│    one element at its boundary.                    │
│                                                    │
│ 4. Middle Replacement:                             │
│    Option 1: nums[i-2] <= nums[i]                  │
│    Replace nums[i-1] to connect both segments.     │
│                                                    │
│    Option 2: nums[i-1] <= nums[i+1]                │
│    Replace nums[i] to connect both segments.       │
│                                                    │
│ 5. Merge previous + current segments:              │
│    ans = max(ans, prevLength + length)             │
│                                                    │
│ 6. Move to next segment:                           │
│    prevSubarrayLength = length                     │
│    i = j + 1                                       │
├────────────────────────────────────────────────────┤
│ Key Idea: One replacement can connect two          │
│           adjacent non-decreasing segments.        │
│                                                    │
│ Time Complexity:  O(n)                             │
│ Space Complexity: O(1)                             │
└────────────────────────────────────────────────────┘

*/
