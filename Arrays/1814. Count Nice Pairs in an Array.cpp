*********************************************APPROACH 1st(BRUTE FORCE)***************************************************
// This will give TLE.

class Solution {// Time Complexity: O(N² × D)                  Space Complexity: O(1)
public:

    // Function to reverse the digits of a number.
    int rev(int num)
    {
        int rev = 0;

        // Extract digits one by one from right to left.
        while(num)
        {
            // Get the last digit of the number.
            int rem = num % 10;

            // Append the extracted digit to the reversed number.
            rev = (rev * 10) + rem;

            // Remove the last digit from the original number.
            num /= 10;
        }

        // Return the reversed number.
        return rev;
    }

    int countNicePairs(vector<int>& nums) {
        int n = nums.size();

        int ans = 0;

        // Check every possible pair (i, j) where i < j.
        for(int i = 0; i < n; i++)
        {
            for(int j = i + 1; j < n; j++)
            {
                // A pair is called nice if:
                // nums[i] + rev(nums[j]) == nums[j] + rev(nums[i])
                if(nums[i] + rev(nums[j]) == nums[j] + rev(nums[i]))
                {
                    // Increment the count when the condition is satisfied.
                    ans++;
                }
            }
        }

        // Return the total number of nice pairs.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│ Problem: Count Nice Pairs in an Array            │
│ Approach: Brute Force (Nested Loops)             │
├──────────────────────────────────────────────────┤
│ Key Idea:                                        │
│ • Generate all possible pairs (i, j), where i<j. │
│ • Reverse both numbers using rev() function.     │
│ • Check the nice pair condition:                 │
│                                                  │
│   nums[i] + rev(nums[j]) ==                      │
│   nums[j] + rev(nums[i])                         │
│                                                  │
│ • If the condition holds, increment ans.         │
│ • Return the total count of nice pairs.          │
├──────────────────────────────────────────────────┤
│ Time Complexity:  O(N² × D)                      │
│ Space Complexity: O(1)                           │
│                                                  │
│ D = Number of digits in a number.                │
└──────────────────────────────────────────────────┘

*/

*************************************************APPROACH 2nd(OPTIMAL)**************************************************

class Solution {// Time Complexity:  O(N × D)                  Space Complexity: O(N)
public:

    // Function to reverse the digits of a number.
    int rev(int num)
    {
        int reversed = 0;

        // Extract digits one by one until the number becomes 0.
        while(num)
        {
            // Extract the last digit.
            int rem = num % 10;

            // Append the extracted digit to the reversed number.
            reversed = (reversed * 10) + rem;

            // Remove the last digit from the original number.
            num /= 10;
        }

        // Return the reversed number.
        return reversed;
    }

    int countNicePairs(vector<int>& nums) {
        int n = nums.size();

        // Stores the total number of nice pairs.
        long long ans = 0;

        // Modulo value to prevent the answer from becoming too large.
        int M = 1e9 + 7;

        // Stores the frequency of each difference (num - rev(num)).
        unordered_map<int,int> ump;

        // Traverse the array only once.
        for(int i = 0; i < n; i++)
        {
            // Calculate the difference between the current number
            // and its reversed number.
            int diff = nums[i] - rev(nums[i]);

            // If this difference appeared previously,
            // all those previous numbers form nice pairs
            // with the current number.
            ans = (ans + ump[diff]) % M;

            // Increase the frequency of the current difference.
            ump[diff]++;
        }

        // Return the total count of nice pairs.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│ Problem: Count Nice Pairs in an Array              │
│ Approach: HashMap + Mathematical Observation       │
├────────────────────────────────────────────────────┤
│ Key Formula:                                       │
│ diff = nums[i] - rev(nums[i])                      │
│                                                    │
│ Key Idea:                                          │
│ • Rearrange the nice pair condition to get:        │
│   nums[i] - rev(nums[i]) =                         │
│   nums[j] - rev(nums[j])                           │
│                                                    │
│ • If two numbers have equal differences, they      │
│   form a nice pair.                                │
│                                                    │
│ Logic:                                             │
│ 1. Calculate diff for the current number.          │
│ 2. Check ump[diff] to find previous numbers        │
│    having the same difference.                     │
│ 3. Add ump[diff] to ans because each previous      │
│    occurrence creates one new nice pair.           │
│ 4. Increment ump[diff] for future elements.        │
│ 5. Apply modulo 10^9 + 7 to keep ans bounded.      │
├────────────────────────────────────────────────────┤
│ Time Complexity:  O(N × D) ≈ O(N) Average          │
│ Space Complexity: O(N)                             │
│                                                    │
│ D = Number of digits in a number.                  │
│                                                    │
│ Optimization:                                      │
│ Replaces O(N²) brute force pair checking with      │
│ HashMap frequency counting in one traversal.       │
└────────────────────────────────────────────────────┘

*/
