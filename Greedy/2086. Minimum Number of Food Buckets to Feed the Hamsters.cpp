
class Solution {// Time Complexity: O(n)                  Auxiliary Space: O(1) 
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();

        // Stores the minimum number of buckets required
        int countFoods = 0;

        // Traverse the string from left to right
        int i = 0;

        while(i < n)
        {
            // If the current position contains a hamster
            if(hamsters[i] == 'H')
            {
                // Case 1: Check whether the right position is empty
                // If yes, place a bucket on the right side
                if(i + 1 < n && hamsters[i + 1] == '.')
                {
                    countFoods++;

                    // Skip the next two positions:
                    // i + 1 contains the bucket
                    // i + 2 is also covered by that bucket
                    // Move to the next unchecked position
                    i += 3;
                }

                // Case 2: Right position is unavailable,
                // but the left position is empty
                else if(i - 1 >= 0 && hamsters[i - 1] == '.')
                {
                    // Place a bucket on the left side
                    countFoods++;

                    // Move to the next position
                    // The current hamster is now covered
                    i++;
                }

                // Case 3: Neither left nor right position
                // is available for placing a bucket
                else
                {
                    // This hamster cannot receive food
                    return -1;
                }
            }
            else
            {
                // Current position is empty
                // Move to the next position
                i++;
            }
        }

        // Return the total number of buckets placed
        return countFoods;
    }
};


/*

┌────────────────────────────────────────────────┐
│ Problem: Minimum Buckets                       │
├────────────────────────────────────────────────┤
│ • Approach: Greedy (Left-to-Right Traversal)   │
│                                                │
│ • Key Idea:                                    │
│   Traverse the string from left to right.      │
│   For every hamster ('H'):                     │
│                                                │
│   1. Check the right position first.           │
│      If empty ('.'), place bucket there.       │
│      Increment count and skip covered indices. │
│                                                │
│   2. Otherwise, check the left position.       │
│      If empty, place bucket on the left.       │
│      Increment count and move forward.         │
│                                                │
│   3. If neither side is empty or available,    │
│      return -1 (hamster cannot be fed).        │
│                                                │
│   Return total buckets placed.                 │
│                                                │
│ • Pattern: Greedy + String Traversal           │
├────────────────────────────────────────────────┤
│ • Time Complexity:       O(n)                  │
│ • Auxiliary Space:       O(1)                  │
└────────────────────────────────────────────────┘

*/
