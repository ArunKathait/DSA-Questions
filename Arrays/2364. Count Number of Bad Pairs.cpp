**********************************************APPROACH 1st(BRUTE FORCE)****************************************************

class Solution {// Time Complexity:  O(N²)                     Space Complexity: O(1)
public:
    long long countBadPairs(vector<int>& nums) {
        int n = nums.size();

        // Stores the total count of bad pairs.
        long long ans = 0;

        // First loop selects the first index of the pair.
        for(int i = 0; i < n; i++)
        {
            // Second loop selects the second index.
            // Start from i + 1 to ensure i < j.
            for(int j = i + 1; j < n; j++)
            {
                // A pair (i, j) is bad if:
                // Difference between indices is NOT equal to
                // difference between their corresponding values.
                if(j - i != nums[j] - nums[i])
                {
                    // Increment the count if the pair is bad.
                    ans++;
                }
            }
        }

        // Return the total number of bad pairs.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Problem: Count Number of Bad Pairs               │
│ Approach: Brute Force (Nested Loops)             │
├──────────────────────────────────────────────────┤
│ Key Idea:                                        │
│ • Check every possible pair (i, j), where i < j. │
│ • Compare index difference with value difference.│
│                                                  │
│ Bad Pair Condition:                              │
│ j - i != nums[j] - nums[i]                       │
│                                                  │
│ Logic:                                           │
│ 1. Fix the first index i.                        │
│ 2. Start the second loop from j = i + 1.         │
│ 3. Check the bad pair condition.                 │
│ 4. If true, increment ans.                       │
│ 5. Return the total count of bad pairs.          │
├──────────────────────────────────────────────────┤
│ Time Complexity:  O(N²)                          │
│ Space Complexity: O(1)                           │
└──────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(OPTIMAL)*****************************************************

class Solution {// TC ---> O(N)                            SC ---> O(N)
public:
    long long countBadPairs(vector<int>& nums) {
        int n = nums.size();

        // Total number of possible pairs.
        long long totalPairs = 1LL * n * (n - 1) / 2;

        // Stores the frequency of each (index - nums[index]).
        unordered_map<int,int> ump;

        long long goodPairs = 0;

        for(int i = 0; i < n; i++)
        {
            // Calculate the difference for the current index.
            int diff = nums[i] - i;

            // Previous indices with the same difference
            // form good pairs with the current index.
            goodPairs += ump[diff];

            // Store the frequency of the current difference.
            ump[diff]++;
        }

        // Bad pairs = Total pairs - Good pairs.
        return totalPairs - goodPairs;
    }
};

/*

┌────────────────────────────────────────────────────┐
│ Problem: Count Number of Bad Pairs                 │
│ Approach: HashMap + Mathematical Observation       │
├────────────────────────────────────────────────────┤
│ Key Formula:                                       │
│ diff = nums[i] - i                                 │
│                                                    │
│ Key Observation:                                   │
│ • Equal differences form GOOD pairs.               │
│ • Different differences form BAD pairs.            │
│ • Bad Pairs = Total Pairs - Good Pairs.            │
│                                                    │
│ Logic:                                             │
│ 1. Calculate total pairs: n * (n - 1) / 2.         │
│ 2. Traverse the array and calculate diff.          │
│ 3. Add ump[diff] to goodPairs because all previous │
│    occurrences of the same diff form good pairs.   │
│ 4. Increment ump[diff] for future elements.        │
│ 5. Return totalPairs - goodPairs.                  │
├────────────────────────────────────────────────────┤
│ Time Complexity:  O(N) Average                     │
│ Space Complexity: O(N)                             │
└────────────────────────────────────────────────────┘

*/
