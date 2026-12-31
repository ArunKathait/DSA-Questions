
class Solution {// Time:  O(n)                           Space: O(1) 
public:
    int findLengthOfShortestSubarray(vector<int>& arr) {
        int n = arr.size();

        int left = 0;
        int right = n - 1;

        // STEP 1: Find the longest non-decreasing prefix.
        // A non-decreasing prefix means every next element
        // must be greater than or equal to the previous element.
        //
        // Keep moving left as long as the prefix remains sorted.
        while(left + 1 < n && arr[left] <= arr[left + 1]) 
        {
            left++;
        }

        // If left reaches the last index, the entire array
        // is already sorted.
        // Therefore, we don't need to remove anything.
        if(left == n - 1) 
        {
            return 0;
        }

        // STEP 2: Find the longest non-decreasing suffix.
        //
        // Start from the last index and move right backwards.
        // Keep moving while the suffix remains sorted.
        while(right > 0 && arr[right - 1] <= arr[right]) 
        {
            right--;
        }

        // STEP 3: Calculate the initial minimum answer.
        //
        // Option 1:
        // Keep the sorted prefix and remove everything after it.
        // Number of removed elements = n - left - 1.
        //
        // Option 2:
        // Keep the sorted suffix and remove everything before it.
        // Number of removed elements = right.
        //
        // Take the minimum of both possibilities.
        int ans = min(n - left - 1, right);

        // STEP 4: Try connecting the sorted prefix and suffix.
        //
        // i traverses the sorted prefix.
        // j traverses the sorted suffix.
        //
        // We want to find two elements such that:
        // arr[i] <= arr[j]
        //
        // This ensures that keeping both portions produces
        // a non-decreasing array.
        int i = 0;
        int j = right;

        while(i <= left && j < n) 
        {
            // CASE 1: Valid connection.
            // The prefix element is smaller than or equal
            // to the suffix element.
            if(arr[i] <= arr[j]) 
            {
                // Elements between i and j must be removed.
                //
                // Example:
                // Index:  0  1  2  3  4  5
                // Array:  1  2  3  10 4  5
                //
                // If i = 2 and j = 4:
                // Remove index 3.
                //
                // Number of elements removed = j - i - 1.
                ans = min(ans, j - i - 1);

                // Try including more elements from the prefix.
                // Move i forward.
                i++;
            }
            else 
            {

                // CASE 2: Invalid connection.
                //
                // arr[i] > arr[j], so these two elements
                // cannot be connected while maintaining sorted order.
                //
                // Move j forward to find a larger element
                // in the sorted suffix.
                j++;
            }
        }

        // Return the minimum number of elements removed
        // to make the remaining array non-decreasing.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│ Problem: 1574. Shortest Subarray to be Removed to Make Array │
│          Sorted                                              │
├──────────────────────────────────────────────────────────────┤
│ Approach: Two Pointers                                       │
│                                                              │
│ 1. Find the longest non-decreasing prefix.                   │
│    left = Last index of the sorted prefix.                   │
│                                                              │
│ 2. Find the longest non-decreasing suffix.                   │
│    right = First index of the sorted suffix.                 │
│                                                              │
│ 3. Calculate the initial answer using two possibilities:     │
│    n - left - 1 = Remove everything after the prefix.        │
│    right        = Remove everything before the suffix.       │
│                                                              │
│ 4. Connect the prefix and suffix using two pointers:         │
│    i starts from 0 and j starts from right.                  │
│                                                              │
│    If arr[i] <= arr[j]:                                      │
│    • Both elements can be connected in sorted order.         │
│    • Remove the elements between them: j - i - 1.            │
│    • Update answer and move i forward.                       │
│                                                              │
│    Otherwise:                                                │
│    • arr[j] is smaller than arr[i].                          │
│    • Move j forward to find a bigger element.                │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│ Key Idea:                                                    │
│ Keep the longest possible sorted prefix and suffix, then     │
│ remove the smallest middle portion needed to connect them.   │
│                                                              │
│ Important Edge Case:                                         │
│ If left == n - 1, the entire array is already sorted.        │
│ Return 0 immediately.                                        │
├──────────────────────────────────────────────────────────────┤
│ Example:                                                     │
│ arr = [1, 2, 3, 10, 4, 2, 3, 5]                              │
│                                                              │
│ Sorted prefix = [1, 2, 3, 10]                                │
│ Sorted suffix = [2, 3, 5]                                    │
│                                                              │
│ Best connection: [1, 2, 3] + [3, 5]                          │
│ Remove: [10, 4, 2]                                           │
│                                                              │
│ Answer = 3                                                   │
├──────────────────────────────────────────────────────────────┤
│ Time Complexity:  O(n)                                       │
│ Space Complexity: O(1)                                       │
├──────────────────────────────────────────────────────────────┤
│ Remember:                                                    │
│ n - left - 1 = Remove suffix                                 │
│ right        = Remove prefix                                 │
│ j - i - 1    = Remove middle portion                         │
└──────────────────────────────────────────────────────────────┘

*/
