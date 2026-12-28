
class Solution {// TIME COMPLEXITY  : O(n)                    SPACE COMPLEXITY : O(n)
public:
    int minLights(vector<int>& lights) {

        int n = lights.size();

        // Difference array to efficiently mark the ranges
        // illuminated by all initially working bulbs.
        vector<int> diff(n, 0);

        // STEP 1: Mark the coverage of every working bulb
        for(int i = 0; i < n; i++)
        {
            // Only consider working bulbs
            if(lights[i] > 0)
            {
                // Calculate the leftmost position illuminated by bulb i
                int left = max(0, i - lights[i]);

                // Calculate the rightmost position illuminated by bulb i
                int right = min(n - 1, i + lights[i]);

                // Start adding illumination from the left position
                diff[left]++;

                // Stop adding illumination after the right position
                if(right + 1 < n)
                {
                    diff[right + 1]--;
                }
            }
        }

        // STEP 2: Find positions that are not illuminated
        int cumulativeSum = 0;
        int count = 0;

        for(int i = 0; i < n; i++)
        {
            // Calculate how many working bulbs illuminate position i
            cumulativeSum += diff[i];

            // If no bulb illuminates this position
            if(cumulativeSum == 0)
            {
                // We need to install a new bulb
                count++;

                // Treat the current position as illuminated
                cumulativeSum++;

                // A newly installed bulb illuminates
                // the current position and the next 2 positions
                int right = min(n - 1, i + 2);

                // Stop its illumination after its coverage ends
                if(right + 1 < n)
                {
                    diff[right + 1]--;
                }
            }
        }

        // Return the minimum number of additional bulbs required
        return count;
    }
};

/*

┌────────────────────────────────────────────────────────────┐
│                    MINIMUM LIGHTS                          │
│             DIFFERENCE ARRAY + GREEDY                      │
├────────────────────────────────────────────────────────────┤
│ PROBLEM UNDERSTANDING                                      │
│                                                            │
│ • Existing working bulb at index i illuminates:            │
│   [i - lights[i], i + lights[i]]                           │
│ • Range is restricted within [0, n-1].                     │
│ • A newly installed bulb at i illuminates [i, i+2].        │
│ • Goal: Install minimum additional bulbs to illuminate     │
│   every position.                                          │
├────────────────────────────────────────────────────────────┤
│ STEP 1: MARK EXISTING BULB COVERAGE                        │
│                                                            │
│ For every working bulb (lights[i] > 0):                    │
│                                                            │
│ left  = max(0, i - lights[i])                              │
│ right = min(n-1, i + lights[i])                            │
│                                                            │
│ diff[left]++                                               │
│ diff[right+1]--                                            │
│                                                            │
│ WHY?                                                       │
│ Instead of increasing every position in the range,         │
│ we mark only where illumination starts and stops.          │
│ Prefix sum will calculate actual coverage later.           │
├────────────────────────────────────────────────────────────┤
│ STEP 2: CALCULATE PREFIX SUM                               │
│                                                            │
│ cumulativeSum += diff[i];                                  │
│                                                            │
│ cumulativeSum tells how many bulbs illuminate position i.  │
│                                                            │
│ cumulativeSum > 0  → Position is illuminated               │
│ cumulativeSum == 0 → Position is NOT illuminated           │
├────────────────────────────────────────────────────────────┤
│ STEP 3: HANDLE AN UNCOVERED POSITION                       │
│                                                            │
│ if(cumulativeSum == 0)                                     │
│                                                            │
│ No existing bulb or previously installed bulb covers i.    │
│ So we must install a new bulb at the current position.     │
│                                                            │
│ count++;                                                   │
│                                                            │
│ WHY INSTALL AT i?                                          │
│ Because i is the first uncovered position. Installing      │
│ a bulb here covers the current position and as many        │
│ upcoming positions as possible.                            │
├────────────────────────────────────────────────────────────┤
│ STEP 4: UPDATE CURRENT COVERAGE                            │
│                                                            │
│ cumulativeSum++;                                           │
│                                                            │
│ WHY?                                                       │
│ We just installed a bulb at i, so position i is now        │
│ illuminated. Increase coverage immediately to avoid        │
│ treating it as uncovered again.                            │
├────────────────────────────────────────────────────────────┤
│ STEP 5: MARK NEW BULB'S COVERAGE                           │
│                                                            │
│ right = min(n-1, i+2);                                     │
│                                                            │
│ New bulb illuminates:                                      │
│             i, i+1, i+2                                    │
│                                                            │
│ if(right+1 < n)                                            │
│     diff[right+1]--;                                       │
│                                                            │
│ WHY?                                                       │
│ The new bulb must stop contributing to coverage after      │
│ its right boundary. The negative update removes its        │
│ contribution from the prefix sum at the next position.     │
│                                                            │
│ NOTE: cumulativeSum++ handles the current position,        │
│ while diff[right+1]-- handles the ending of its range.     │
├────────────────────────────────────────────────────────────┤
│ GREEDY INTUITION                                           │
│                                                            │
│ Scan from LEFT to RIGHT.                                   │
│                                                            │
│ If a position is already illuminated → Do nothing.         │
│ If a position is uncovered → Install a bulb there.         │
│                                                            │
│ This is optimal because the first uncovered position       │
│ must be covered, and installing a bulb there covers        │
│ the maximum possible distance to its right.                │
├────────────────────────────────────────────────────────────┤
│ IMPORTANT VARIABLES                                        │
│                                                            │
│ diff[]          → Tracks where bulb coverage starts/ends.  │
│ cumulativeSum   → Number of bulbs covering current index.  │
│ count           → Number of additional bulbs installed.    │
│ left, right     → Coverage boundaries of a bulb.           │
├────────────────────────────────────────────────────────────┤
│ COMPLEXITY                                                 │
│                                                            │
│ Time  : O(n)                                               │
│         First traversal to mark existing bulbs: O(n)       │
│         Second traversal to find uncovered positions: O(n) │
│                                                            │
│ Space : O(n)                                               │
│         Difference array of size n.                        │
├────────────────────────────────────────────────────────────┤
│ INTERVIEW ONE-LINER                                        │
│                                                            │
│ First mark all existing bulb coverage using a difference   │
│ array. Then scan using prefix sum and greedily install a   │
│ new bulb at every first uncovered position. Each new bulb  │
│ covers the current and next two positions.                 │
└────────────────────────────────────────────────────────────┘

*/
