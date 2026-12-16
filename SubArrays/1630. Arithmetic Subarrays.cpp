***********************************************APPROACH 1st(BRUTE FORCE)**************************************************

class Solution {// Time:  O(m × k log k)                        Space: O(k)
public:
    bool check(vector<int> arr)
    {
        int n = arr.size();

        // Step 1: Sort the array because rearrangement is allowed.
        sort(arr.begin(), arr.end());

        // Step 2: Calculate the difference between
        // the first two elements after sorting.
        int diff = arr[1] - arr[0];

        // Step 3: Check whether every consecutive
        // element has the same difference.
        for(int i = 2; i < n; i++)
        {
            // If the current difference is not equal
            // to the initial difference, it is not arithmetic.
            if(arr[i] - arr[i - 1] != diff)
            {
                return false;
            }
        }

        // All consecutive differences are equal.
        return true;
    }

    vector<bool> checkArithmeticSubarrays(vector<int>& nums, vector<int>& l, vector<int>& r) {

        // Number of queries.
        int n = l.size();

        // Stores the result of every query.
        vector<bool> ans;

        // Process each query one by one.
        for(int i = 0; i < n; i++)
        {
            // Get the starting and ending indices
            // of the current query.
            int start = l[i];
            int end = r[i];

            // Extract the subarray from nums[start] to nums[end].
            // end + 1 is used because the ending iterator is exclusive.
            vector<int> arr(nums.begin() + start, nums.begin() + end + 1);

            // Check whether the extracted subarray
            // can form an arithmetic sequence after sorting.
            bool isAp = check(arr);

            // Store the result of the current query.
            ans.push_back(isAp);
        }

        // Return the results of all queries.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│              ARITHMETIC SUBARRAYS                │
├──────────────────────────────────────────────────┤
│ Approach: Sorting                                │
│                                                  │
│ Problem: Check whether each queried subarray     │
│ can be rearranged to form an arithmetic sequence.│
│                                                  │
│ Steps:                                           │
│ 1. Extract elements from nums[l[i]] to nums[r[i]].│
│ 2. Sort the extracted subarray because           │
│    rearrangement is allowed.                     │
│ 3. Calculate the initial common difference:      │
│    diff = arr[1] - arr[0]                        │
│ 4. Traverse from index 2 and compare consecutive│
│    differences:                                  │
│    arr[i] - arr[i-1] == diff                     │
│ 5. If any difference is unequal, return false.   │
│    Otherwise, return true.                       │
│                                                  │
│ Example:                                         │
│ Input:  [4, 6, 5]                                │
│ Sorted: [4, 5, 6]                                │
│                                                  │
│ Differences: 5-4 = 1, 6-5 = 1                    │
│ Result: true                                     │
│                                                  │
│ Key Idea:                                        │
│ Sorting puts elements in their possible          │
│ arithmetic order. Equal consecutive differences  │
│ confirm an arithmetic sequence.                  │
│                                                  │
│ Time Complexity:  O(m × k log k)                 │
│ Space Complexity: O(k)                           │
└──────────────────────────────────────────────────┘

*/

************************************************APPROACH 2nd(OPTIMAL)*****************************************************

class Solution {// Time Complexity:  O(m × k)                         Space Complexity: O(k)
public:
    bool check(vector<int>& arr)
    {
        int n = arr.size();

        // Initialize minimum and maximum values.
        int minVal = INT_MAX;
        int maxVal = INT_MIN;

        // Store all elements to check whether
        // the expected arithmetic sequence elements exist.
        unordered_set<int> st;

        // Find the minimum and maximum elements
        // and insert all elements into the hash set.
        for(auto &num : arr)
        {
            minVal = min(minVal, num);
            maxVal = max(maxVal, num);

            st.insert(num);
        }

        // The total difference (maxVal - minVal)
        // must be divisible by (n - 1).
        // Otherwise, an integer common difference
        // is not possible.
        if((maxVal - minVal) % (n - 1) != 0)
        {
            return false;
        }

        // Calculate the common difference.
        int diff = (maxVal - minVal) / (n - 1);

        // Start generating the expected arithmetic sequence
        // from the minimum element.
        int currentNum = minVal;

        // Generate expected elements until maxVal.
        while(currentNum < maxVal)
        {
            // If the expected element is missing
            // from the original subarray, it cannot
            // form an arithmetic sequence.
            if(!st.count(currentNum))
            {
                return false;
            }

            // Move to the next expected element
            // by adding the common difference.
            currentNum += diff;
        }

        // All expected elements are present.
        return true;
    }

    vector<bool> checkArithmeticSubarrays(vector<int>& nums, vector<int>& l, vector<int>& r) {

        // Number of range queries.
        int n = l.size();

        // Stores the result of every query.
        vector<bool> ans;

        // Process each query independently.
        for(int i = 0; i < n; i++)
        {
            // Get the starting and ending indices.
            int start = l[i];
            int end = r[i];

            // Extract the current subarray.
            // end + 1 is used because the ending iterator
            // in the vector constructor is exclusive.
            vector<int> arr(nums.begin() + start, nums.begin() + end + 1);

            // Check whether this subarray can form
            // an arithmetic progression after rearrangement.
            bool isAp = check(arr);

            // Store the result of the current query.
            ans.push_back(isAp);
        }

        // Return the results of all queries.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│               ARITHMETIC SUBARRAYS                 │
├────────────────────────────────────────────────────┤
│ Approach: Min/Max + Unordered Set                  │
│                                                    │
│ Problem: Check whether a subarray can be           │
│ rearranged to form an arithmetic progression.      │
│                                                    │
│ Steps:                                             │
│                                                    │
│ 1. Find minimum and maximum elements.              │
│    Store all elements in an unordered_set.         │
│                                                    │
│ 2. Handle the special case:                        │
│    If min == max, all elements are equal.          │
│    Return true.                                    │
│                                                    │
│ 3. Check whether a valid integer difference        │
│    is possible:                                    │
│    (max - min) % (n - 1) == 0                      │
│                                                    │
│ 4. Calculate common difference:                    │
│    diff = (max - min) / (n - 1)                    │
│    An AP with n elements has n-1 equal gaps.       │
│                                                    │
│ 5. Generate expected AP elements:                  │
│    currentNum = min                                │
│    currentNum += diff                              │
│                                                    │
│ 6. Check each expected element in the set.         │
│    If any element is missing → false.              │
│    If all elements exist → true.                   │
│                                                    │
├────────────────────────────────────────────────────┤
│ EXAMPLE:                                           │
│ Input: [4, 6, 5]                                   │
│ min = 4, max = 6, n = 3                            │
│                                                    │
│ diff = (6 - 4) / (3 - 1) = 1                       │
│                                                    │
│ Expected AP: 4, 5, 6                               │
│ Hash Set:    {4, 5, 6}                             │
│                                                    │
│ All expected elements exist → true                 │
├────────────────────────────────────────────────────┤
│ KEY IDEA:                                          │
│ Sorting is avoided by calculating the expected     │
│ arithmetic sequence using min, max and diff.       │
│ Hash Set provides fast element lookup.             │
├────────────────────────────────────────────────────┤
│ Time Complexity:  O(m × k) average                 │
│ Space Complexity: O(k)                             │
└────────────────────────────────────────────────────┘

*/
