
class Solution {// Time:  O(n log n)                             Space: O(n) 
public:
    int maxEvents(vector<vector<int>>& events) {
        int n = events.size();

        // Sort events by starting day.
        // If starting days are equal, sort by ending day.
        sort(events.begin(), events.end());

        // Min Heap stores the ending days of available events.
        // The event with the earliest ending day stays at the top.
        priority_queue<int, vector<int>, greater<int>> pq;

        // Start from the first event's starting day.
        int day = events[0][0];

        // Pointer to process events one by one.
        int i = 0;

        // Stores the maximum number of events attended.
        int count = 0;

        // Continue while there are unprocessed events
        // or events available in the heap.
        while (!pq.empty() || i < n) 
        {
            // If no event is currently available,
            // jump directly to the next event's starting day.
            if (pq.empty()) 
            {
                day = events[i][0];
            }

            // Add all events that start on the current day
            // into the min heap.
            while (i < n && events[i][0] == day) 
            {
                pq.push(events[i][1]);
                i++;
            }

            // If at least one event is available,
            // attend the event that ends earliest.
            if (!pq.empty()) 
            {
                pq.pop();
                count++;
            }

            // Move to the next day.
            day++;

            // Remove events whose ending day is already passed.
            // Such events can no longer be attended.
            while (!pq.empty() && pq.top() < day) 
            {
                pq.pop();
            }
        }

        // Return the maximum number of events attended.
        return count;
    }
};

/*

┌────────────────────────────────────────────────┐
│ 1353. Maximum Number of Events That Can Be     │
│ Attended                                       │
├────────────────────────────────────────────────┤
│ Pattern: Greedy + Min Heap + Sorting           │
│                                                │
│ Problem:                                       │
│ Each event has [startDay, endDay].             │
│ Attend at most ONE event per day.              │
│ Find the maximum number of events we can attend.│
│                                                │
│ Approach:                                      │
│ 1. Sort events by starting day.                │
│ 2. Use Min Heap to store ending days.          │
│ 3. For current day, add all events starting    │
│    on that day into the heap.                  │
│ 4. Attend the event with the earliest ending   │
│    day (pq.top()).                             │
│ 5. Remove it using pq.pop().                   │
│ 6. Increment day and remove expired events     │
│    where endingDay < currentDay.               │
│ 7. If heap becomes empty, jump directly to     │
│    the next event's starting day.              │
│                                                │
│ Why Min Heap?                                  │
│ Always attend the event with the earliest      │
│ deadline because it has the least flexibility. │
│ Events ending later can be attended on future  │
│ days.                                          │
│                                                │
│ Important Conditions:                          │
│ pq.empty() → Jump to next starting day.        │
│ events[i][0] == day → Add today's events.      │
│ pq.pop() → Attend earliest-ending event.       │
│ pq.top() < day → Remove expired events.        │
│                                                │
│ Time Complexity:                               │
│ O(n log n) → Sorting + Heap operations.        │
│                                                │
│ Space Complexity:                              │
│ O(n) → Min Heap can store up to n events.      │
│                                                │
│ Key Greedy Rule:                               │
│ Among all available events, attend the one     │
│ that expires earliest.                         │
└────────────────────────────────────────────────┘

*/
