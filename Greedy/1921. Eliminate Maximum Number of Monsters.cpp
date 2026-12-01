

class Solution {//  Time:  O(N log N)                     Space: O(N) 
public:
    int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        int n = dist.size();

        vector<int> time;

        // Calculate the time required for each monster to reach the city.
        // ceil() is used because even if a monster takes a fraction of
        // a minute, it will reach the city at the next integer minute.
        for(int i = 0; i < n; i++)
        {
            time.push_back(ceil((float)dist[i] / speed[i]));
        }

        // Sort monsters by their arrival time.
        // We should eliminate the monster that reaches the city first.
        sort(time.begin(), time.end());

        // First monster is eliminated at minute 0.
        // It will reach the city after time[0] minutes.
        int timePassed = 1;
        int totalKill = 1;

        // Start from the second monster because the first one
        // has already been eliminated.
        for(int i = 1; i < time.size(); i++)
        {
            // Calculate the remaining time before this monster
            // reaches the city.
            int current = time[i] - timePassed;

            // If remaining time is 0 or negative,
            // the monster has already reached the city.
            // So, we cannot eliminate it.
            if(current <= 0)
            {
                return totalKill;
            }

            // Otherwise, eliminate this monster.
            totalKill++;

            // One minute passes after eliminating this monster.
            timePassed++;
        }

        // All monsters have been eliminated successfully.
        return totalKill;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Eliminate Maximum Monsters (LC 1921)         │
├──────────────────────────────────────────────┤
│ Approach: Greedy + Sorting                   │
│                                              │
│ Key Idea:                                    │
│ Kill monsters in increasing order of their   │
│ arrival time, eliminating one every minute.  │
│                                              │
│ 1. Calculate arrival time using ceil().      │
│ 2. Sort arrival times in ascending order.    │
│ 3. Kill the first monster at minute 0.       │
│ 4. For each next monster, check:             │
│    arrivalTime - timePassed <= 0             │
│ 5. If true, stop; otherwise kill it and      │
│    increment timePassed and totalKill.       │
│                                              │
│ Time:  O(N log N)                            │
│ Space: O(N)                                  │
└──────────────────────────────────────────────┘

*/
