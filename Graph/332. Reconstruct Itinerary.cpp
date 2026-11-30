

class Solution {// Time:  O(E!)                         Space: O(V + E)
public:
    bool dfs(string fromCity, vector<string>& path, vector<string>& ans,
             unordered_map<string, vector<string>>& adj, int numTickets)
    {
        // Add the current city to our itinerary
        path.push_back(fromCity);

        // If the itinerary contains numTickets + 1 cities,
        // it means we have successfully used all tickets.
        if(path.size() == numTickets + 1)
        {
            ans = path;
            return true;
        }

        // Get the adjacency list of the current city by reference.
        // This allows us to modify the original list of tickets.
        vector<string>& neighbors = adj[fromCity];

        // Try visiting every available destination from the current city.
        for(int i = 0; i < neighbors.size(); i++)
        {
            // Select the next destination
            string toCity = neighbors[i];

            // Remove this ticket because each ticket can be used only once.
            // Erasing it also prevents us from using the same ticket again
            // in the current DFS path.
            neighbors.erase(neighbors.begin() + i);

            // Recursively explore the itinerary starting from toCity.
            if(dfs(toCity, path, ans, adj, numTickets) == true)
            {
                // A valid itinerary is found.
                // Return true without further backtracking.
                return true;
            }

            // Backtracking:
            // If this destination does not lead to a valid itinerary,
            // restore the removed ticket at its original position.
            neighbors.insert(neighbors.begin() + i, toCity);
        }

        // No destination from this city leads to a valid itinerary.
        // Remove the current city from the path before returning.
        path.pop_back();

        return false;
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {

        // Adjacency list:
        // Stores the destination city for every departure city.
        unordered_map<string, vector<string>> adj;

        // Build the graph using the given tickets.
        for(auto &ticket : tickets)
        {
            string u = ticket[0];
            string v = ticket[1];

            // There is a directed edge from u to v.
            adj[u].push_back(v);
        }

        // Sort every adjacency list alphabetically.
        // This ensures we explore destinations in lexicographical order.
        for(auto &edges : adj)
        {
            sort(edges.second.begin(), edges.second.end());
        }

        // Stores the final valid itinerary.
        vector<string> ans;

        // Stores the current DFS path.
        vector<string> path;

        // Total number of tickets that must be used.
        int numTickets = tickets.size();

        // Every valid itinerary must start from JFK.
        dfs("JFK", path, ans, adj, numTickets);

        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Reconstruct Itinerary (LeetCode 332)         │
├──────────────────────────────────────────────┤
│ Approach: DFS + Backtracking                 │
│                                              │
│ Key Idea:                                    │
│ Use every ticket exactly once to construct   │
│ a valid itinerary starting from JFK.         │
│                                              │
│ 1. Build adjacency list using tickets.       │
│ 2. Sort destinations lexicographically.      │
│ 3. Start DFS from JFK.                       │
│ 4. Remove the used ticket before DFS.        │
│ 5. If route fails, restore ticket.           │
│ 6. Stop when path.size() == E + 1.           │
│                                              │
│ Time:  O(E!)                                 │
│ Space: O(V + E)                              │
│                                              │
│ E = Number of tickets                        │
│ V = Number of cities                         │
└──────────────────────────────────────────────┘

*/
