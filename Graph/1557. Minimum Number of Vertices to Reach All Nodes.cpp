
class Solution {// Time Complexity: O(V + E)                Space Complexity: O(V) 
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {

        // Create a boolean array to track whether a node has an incoming edge.
        // Initially, assume every node has no incoming edge.
        vector<bool> indegree(n, false);

        // Traverse all directed edges in the graph.
        for(auto &edge : edges)
        {
            int u = edge[0]; // Source node
            int v = edge[1]; // Destination node

            // Mark the destination node as having an incoming edge.
            indegree[v] = true;
        }

        vector<int> ans;

        // Find all nodes that have no incoming edges (indegree = 0).
        for(int i = 0; i < n; i++)
        {
            // A node with no incoming edge must be included
            // in the smallest set of vertices.
            if(indegree[i] == false)
            {
                ans.push_back(i);
            }
        }

        // Return all vertices with indegree = 0.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│ Smallest Set of Vertices to Reach All Nodes    │
├────────────────────────────────────────────────┤
│ Approach: Indegree (Graph)                     │
│                                                │
│ Key Idea:                                      │
│ Every node with indegree = 0 must be included  │
│ in the starting set because no other node      │
│ can reach it.                                  │
│                                                │
│ 1. Create a boolean indegree array.            │
│ 2. Traverse edges (u, v).                      │
│ 3. Mark indegree[v] = true.                    │
│ 4. Add all nodes with indegree = 0 to answer.  │
│                                                │
│ Time Complexity:  O(V + E)                     │
│ Space Complexity: O(V)                         │
│ Extra Space:      O(V)                         │
└────────────────────────────────────────────────┘

*/
