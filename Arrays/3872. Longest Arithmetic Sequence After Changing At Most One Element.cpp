
class Solution {// TC --> O(N)                                SC ---> O(1)
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        // Minimum possible answer is 2 because
        // any two elements can form an arithmetic subarray.
        int ans = 2;

        int length = 2;

        // ------------------------------------------------
        // PART 1: Find the longest arithmetic subarray
        // without modifying any element.
        // ------------------------------------------------

        for(int i = 2; i < n; i++)
        {
            // Check whether the current difference is equal
            // to the previous difference.
            if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2])
            {
                // If differences are equal, extend the
                // current arithmetic subarray.
                length++;
            }
            else
            {
                // If differences are different, start
                // a new arithmetic subarray of length 2.
                length = 2;
            }

            // Update the maximum answer.
            ans = max(ans, min(n, length + 1));
        }

        // ------------------------------------------------
        // PART 2: Try modifying one element to extend
        // an arithmetic subarray.
        // ------------------------------------------------

        // Consider each index i as the element that
        // we are allowed to modify.
        for(int i = 1; i + 1 < n; i++)
        {
            // Calculate the difference between the elements
            // on the left and right of the current index.
            int gap = nums[i+1] - nums[i-1];

            // To make three consecutive elements arithmetic,
            // gap must be divisible by 2.
            // Otherwise, the required middle value is not an integer.
            if(gap % 2 != 0)
            {
                continue;
            }

            // Required common difference.
            int diff = gap / 2;

            // Required value at index i would be:
            // nums[i-1] + diff.
            //
            // If nums[i] already has this value, we don't
            // need to modify it. The first loop handles
            // existing arithmetic subarrays.
            if(nums[i] == nums[i-1] + diff)
            {
                continue;
            }

            // Count consecutive elements on the LEFT
            // having the required common difference.
            int left = 1;

            for(int j = i-1; j >= 1 && nums[j] - nums[j-1] == diff; j--)
            {
                // Extend the left arithmetic subarray.
                left++;
            }

            // Count consecutive elements on the RIGHT
            // having the required common difference.
            int right = 1;

            for(int j = i+1; j + 1 < n && nums[j+1] - nums[j] == diff; j++)
            {
                // Extend the right arithmetic subarray.
                right++;
            }

            // The modified element connects both sides.
            //
            // Total length =
            // left elements + modified element + right elements.
            ans = max(ans, left + 1 + right);
        }

        // Return the maximum arithmetic subarray length.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────────┐
│          LONGEST ARITHMETIC SUBARRAY                   │
├────────────────────────────────────────────────────────┤
│ Approach: Two Passes (Without + With Modification)     │
│                                                        │
│ 1. First Pass – No Modification:                       │
│    • Compare consecutive differences:                  │
│      nums[i] - nums[i-1] == nums[i-1] - nums[i-2]      │
│    • If equal, increase the current length.            │
│    • Otherwise, reset length to 2.                     │
│    • Update the maximum length.                        │
│                                                        │
│ 2. Second Pass – Modify One Element:                   │
│    • Assume nums[i] is the element we can change.      │
│    • Use its neighbors to calculate the required       │
│      common difference:                                │
│      diff = (nums[i+1] - nums[i-1]) / 2                │
│    • If the gap is odd, skip because an integer        │
│      middle value cannot produce equal differences.    │
│    • If nums[i] is already correct, skip; the first    │
│      pass handles this case.                           │
│    • Expand left and right while adjacent differences  │
│      equal diff.                                       │
│    • Total length = left + 1 + right.                  │
│                                                        │
├────────────────────────────────────────────────────────┤
│ Example:                                               │
│ nums = [1, 3, 7, 9]                                    │
│                                                        │
│ Choose nums[1] = 3 as the element to modify.           │
│ Required diff = (7 - 1) / 2 = 3                        │
│ Change 3 → 4                                           │
│ Result: [1, 4, 7, 9]                                   │
│                                                        │
│ [1, 4, 7] forms an arithmetic subarray of length 3.    │
├────────────────────────────────────────────────────────┤
│ Time Complexity:                                       │
│ Best Case:  O(n)                                       │
│ Worst Case: O(n²) based on nested scans                │
│                                                        │
│ Space Complexity: O(1)                                 │
├────────────────────────────────────────────────────────┤
│ Key Idea: First find the existing arithmetic subarray, │
│ then try modifying each middle element and extend the  │
│ sequence in both directions.                           │
└────────────────────────────────────────────────────────┘

*/
