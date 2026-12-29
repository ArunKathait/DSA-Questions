
class Solution {//  TIME:  O(2^N * N * (N + E))                            SPACE: O(2^N) DP + O(N) 
public:
    // dp[mask] stores the maximum profit possible
    // when the set bits in mask represent already selected nodes.
    int dp[1 << 22];

    int solve(int mask, int n, vector<int>& indegree,
              vector<int>& score, unordered_map<int,vector<int>>& adj)
    {
        // Base case:
        // If all n nodes are selected, no more profit can be earned.
        if(mask == (1 << n) - 1)
        {
            return 0;
        }

        // If this mask was already calculated,
        // return the previously stored answer.
        if(dp[mask] != -1)
        {
            return dp[mask];
        }

        // Current position in the ordering.
        // Number of selected nodes + 1.
        int pos = __builtin_popcount(mask) + 1;

        // Stores the maximum profit among all valid choices.
        int best = 0;

        // Try selecting every node that is not yet selected.
        for(int i = 0; i < n; i++)
        {
            // If node i is already selected, skip it.
            if(mask & (1 << i))
            {
                continue;
            }

            // A node can be selected only when its indegree is 0.
            // Indegree 0 means all its prerequisites are completed.
            if(indegree[i] != 0)
            {
                continue;
            }

            // Temporarily remove the outgoing edges of node i.
            // This decreases the indegree of its children because
            // node i is now considered selected.
            for(int &child : adj[i])
            {
                indegree[child]--;
            }

            // Calculate the profit of selecting node i at position pos.
            //
            // Current profit = score[i] * pos
            //
            // Recursively calculate the maximum profit for
            // the remaining nodes after selecting node i.
            best = max(best,
                       score[i] * pos +
                       solve(mask | (1 << i), n, indegree, score, adj));

            // BACKTRACKING:
            // Restore the indegrees because we need to try
            // other possible nodes at the current position.
            for(int &child : adj[i])
            {
                indegree[child]++;
            }
        }

        // Store and return the maximum profit for this mask.
        return dp[mask] = best;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score)
    {
        // Adjacency list to represent the directed graph.
        unordered_map<int,vector<int>> adj;

        // indegree[i] stores the number of incoming edges to node i.
        vector<int> indegree(n, 0);

        // Build the graph and calculate indegrees.
        for(auto &edge : edges)
        {
            int u = edge[0];
            int v = edge[1];

            // Directed edge u -> v means u must come before v.
            adj[u].push_back(v);

            // Increase indegree of v.
            indegree[v]++;
        }

        // Initialize all DP states with -1 (uncomputed).
        memset(dp, -1, sizeof(dp));

        // Start with mask = 0 because no nodes are selected.
        return solve(0, n, indegree, score, adj);
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       MAXIMUM PROFIT – BITMASK DP + TOPOLOGICAL SORT     │
├──────────────────────────────────────────────────────────┤
│ APPROACH: DFS + Bitmask DP + Indegree + Backtracking     │
├──────────────────────────────────────────────────────────┤
│ 1. GRAPH CONSTRUCTION                                    │
│                                                          │
│ • Build an adjacency list using directed edges u → v.    │
│ • u must be selected before v.                           │
│ • Calculate indegree[v] for every node.                  │
│                                                          │
│ 2. BITMASK REPRESENTATION                                │
│                                                          │
│ • mask represents which nodes are already selected.      │
│ • Bit = 1 → Node is already selected.                    │
│ • Bit = 0 → Node is not selected yet.                    │
│                                                          │
│ • (mask & (1 << i)) checks whether node i is selected.   │
│ • (mask | (1 << i)) marks node i as selected.            │
│                                                          │
│ 3. FIND CURRENT POSITION                                 │
│                                                          │
│ • __builtin_popcount(mask) counts selected nodes.        │
│ • pos = popcount(mask) + 1.                              │
│ • This gives the position of the next selected node.     │
│                                                          │
│ 4. CHOOSE A VALID NODE                                   │
│                                                          │
│ • Try every node that is not already selected.           │
│ • Only select nodes whose indegree == 0.                 │
│ • Indegree 0 means all prerequisites are completed.      │
│                                                          │
│ 5. UPDATE GRAPH TEMPORARILY                              │
│                                                          │
│ • After selecting node i, decrease indegree of all       │
│   its children because their prerequisite is completed.  │
│ • Calculate current profit = score[i] * pos.             │
│ • Recursively solve the remaining nodes using the        │
│   updated mask.                                          │
│                                                          │
│ 6. BACKTRACKING                                          │
│                                                          │
│ • Restore children's indegrees after recursion.          │
│ • This ensures other possible node selections start      │
│   with the correct graph state.                          │
│                                                          │
│ 7. DP MEMOIZATION                                        │
│                                                          │
│ • dp[mask] stores maximum additional profit possible     │
│   after selecting all nodes represented by mask.         │
│ • If dp[mask] is already calculated, reuse its answer.   │
│ • Try all valid choices and store the maximum profit.    │
├──────────────────────────────────────────────────────────┤
│ DP STATE:                                                │
│ dp[mask] = Maximum profit obtainable from remaining      │
│            nodes after selecting the nodes in mask.      │
│                                                          │
│ TRANSITION:                                              │
│ dp[mask] = max(score[i] * pos +                          │
│                solve(mask | (1 << i)))                   │
│                                                          │
│ CONDITION: Node i must be unselected and indegree[i]=0.  │
├──────────────────────────────────────────────────────────┤
│ BASE CASE:                                               │
│ mask == (1 << n) - 1                                     │
│ All nodes are selected → No remaining profit → 0.        │
├──────────────────────────────────────────────────────────┤
│ WHY THESE TECHNIQUES?                                    │
│                                                          │
│ Bitmask DP: Remembers the selected nodes and avoids      │
│             recalculating the same selection state.      │
│                                                          │
│ Indegree:   Ensures dependency constraints are followed. │
│                                                          │
│ Backtracking: Restores indegrees to explore other valid  │
│               topological orderings.                     │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│                                                          │
│ DP STATES:  O(2^N)                                       │
│ TIME:       O(2^N * N * (N + E)) upper bound             │
│ DP SPACE:   O(2^N)                                       │
│ STACK:      O(N)                                         │
├──────────────────────────────────────────────────────────┤
│ PATTERN: DAG + Bitmask DP + Topological Ordering         │
│                                                          │
│ KEY INSIGHT: Try every currently available node,         │
│ calculate its position-based profit, and choose the      │
│ ordering that gives the maximum total profit.            │
└──────────────────────────────────────────────────────────┘

*/
