
class Solution {// Time Complexity: O(E + V)                     Auxiliary Space: O(E + V)
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();

        // Adjacency list to store directed edges
        // u -> v means we can travel from u to v
        unordered_map<int,vector<int>>adj;

        // Track incoming and outgoing edges for every node
        unordered_map<int,int>indegree;
        unordered_map<int,int>outdegree;

        // Build the directed graph
        for(auto &pair:pairs)
        {
            int u = pair[0];
            int v = pair[1];

            // Add directed edge u -> v
            adj[u].push_back(v);

            // Update indegree and outdegree
            indegree[v]++;
            outdegree[u]++;
        }

        // Initially, assume the first pair's starting node
        // is the starting node of our Eulerian Path
        int startingNode = pairs[0][0];

        // Find the starting node using degree difference
        // For an Eulerian Path:
        // Starting node: outdegree - indegree = 1
        // Ending node:   outdegree - indegree = -1
        // Other nodes:   outdegree - indegree = 0
        for(auto &it:adj)
        {
            int node = it.first;

            if(outdegree[node] - indegree[node] == 1)
            {
                startingNode = node;
                break;
            }
        }

        // Stores the Eulerian Path in reverse order initially
        vector<int>EulerPath;

        // Stack is used to perform iterative DFS
        stack<int>st;

        // Start DFS from the identified starting node
        st.push(startingNode);

        while(!st.empty())
        {
            // Get the current node from the top of the stack
            int node = st.top();

            // If the current node has unused outgoing edges
            if(!adj[node].empty())
            {
                // Pick an outgoing neighbor
                int neighbor = adj[node].back();

                // Remove the edge because we have used it
                // Each edge must be visited exactly once
                adj[node].pop_back();

                // Move to the neighboring node
                st.push(neighbor);
            }
            else
            {
                // No unused outgoing edges are left
                // Add this node to the Eulerian Path
                // This is done during backtracking
                EulerPath.push_back(node);

                // Remove the processed node from the stack
                st.pop();
            }
        }

        // Nodes were added in reverse order during backtracking
        // Reverse to get the correct Eulerian Path
        reverse(EulerPath.begin(),EulerPath.end());

        // Convert consecutive nodes into directed pairs
        vector<vector<int>>ans;

        for(int i=0;i<EulerPath.size() - 1;i++)
        {
            // Every two consecutive nodes represent one edge
            ans.push_back({EulerPath[i],EulerPath[i+1]});
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Valid Arrangement of Pairs          │
├──────────────────────────────────────────────┤
│ • Approach: Hierholzer's Algorithm           │
│                                              │
│ • Key Idea:                                  │
│   Treat each pair [u, v] as a directed edge. │
│   Find starting node using:                  │
│   outdegree - indegree = 1                   │
│                                              │
│   Use stack to traverse unused edges.        │
│   Remove each edge after visiting it.        │
│   If no outgoing edges remain, add node      │
│   to EulerPath and pop from stack.           │
│                                              │
│   Reverse EulerPath and form consecutive     │
│   nodes into pairs.                          │
│                                              │
│ • Pattern: Directed Graph + Eulerian Path    │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(E + V)            │
│ • Auxiliary Space:       O(E + V)            │
└──────────────────────────────────────────────┘

*/
