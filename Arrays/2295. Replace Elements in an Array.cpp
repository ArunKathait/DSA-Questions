
class Solution {// Time Complexity: O(n + m)                    Space Complexity: O(n)
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();

        // Store each number and its corresponding index.
        // Key   -> Number
        // Value -> Index where the number is present in nums.
        unordered_map<int,int> ump;

        for(int i = 0; i < n; i++)
        {
            ump[nums[i]] = i;
        }

        // Process each operation [num, newNum].
        for(auto &x : operations)
        {
            int num = x[0];       // Number that needs to be replaced.
            int index = ump[num]; // Find the current index of this number.

            // Remove the old number from the map.
            ump.erase(x[0]);

            // Replace the old number with the new number in the array.
            nums[index] = x[1];

            // Store the new number with its corresponding index.
            ump[x[1]] = index;
        }

        // Return the modified array.
        return nums;
    }
};

/*

┌────────────────────────────────────────────────┐
│ Problem: Array Change                          │
├────────────────────────────────────────────────┤
│ • Approach: Hash Map (Number -> Index)         │
│                                                │
│ • Key Idea:                                    │
│   Store each number with its array index in    │
│   an unordered_map. For every operation,       │
│   find the old number's index in O(1) average, │
│   erase the old mapping, update the array,     │
│   and insert the new number with the same      │
│   index.                                       │
│                                                │
│ • Time Complexity: O(n + m)                    │
│   - O(n) to build the map.                     │
│   - O(m) to process all operations.            │
│                                                │
│ • Space Complexity: O(n)                       │
│ • Extra Space: O(n) for the hash map.          │
└────────────────────────────────────────────────┘

*/
