**********************************************APPROACH 1st(DFS)*************************************************************

class Solution {// TIME COMPLEXITY:  O(n)                     SPACE COMPLEXITY: O(n)
public:
    // Calculates the distance of every reachable node
    // from the given starting node.
    void dfs(int node, vector<int>& edges, vector<int>& distNode)
    {
        int d = 0;  // Distance from the starting node

        // Continue traversal while:
        // 1. Current node is not -1 (a valid node exists).
        // 2. Current node has not been visited yet.
        while(node != -1 && distNode[node] == -1)
        {
            // Store the distance of the current node
            // from the starting node.
            distNode[node] = d;

            // Move to the next node using the outgoing edge.
            node = edges[node];

            // Increase distance by 1 for the next node.
            d++;
        }

        // Loop stops if we reach -1 or encounter
        // an already visited node (cycle).
    }

    int closestMeetingNode(vector<int>& edges, int node1, int node2) {
        int n = edges.size();

        // Stores the distance of each node from node1.
        // -1 means the node is not reachable.
        vector<int> distNode1(n, -1);

        // Stores the distance of each node from node2.
        // -1 means the node is not reachable.
        vector<int> distNode2(n, -1);

        // Calculate distances starting from node1.
        dfs(node1, edges, distNode1);

        // Calculate distances starting from node2.
        dfs(node2, edges, distNode2);

        int ans = -1;               // Stores the closest meeting node.
        int minDistance = INT_MAX;  // Stores minimum maximum distance.

        // Check every node to find a common reachable node.
        for(int i = 0; i < n; i++)
        {
            // A valid meeting node must be reachable
            // from BOTH node1 and node2.
            if(distNode1[i] != -1 && distNode2[i] != -1)
            {
                // Calculate the maximum of the two distances.
                // We want to minimize this value.
                int maxDistance = max(distNode1[i], distNode2[i]);

                // Update answer if we find a smaller
                // maximum distance.
                if(maxDistance < minDistance)
                {
                    minDistance = maxDistance;
                    ans = i;
                }

                // We use < instead of <= because we want
                // the smallest index when distances are equal.
                // Since we traverse from left to right,
                // the first node with the minimum distance wins.
            }
        }

        // Return the closest meeting node.
        // Returns -1 if no common reachable node exists.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       FIND CLOSEST NODE TO GIVEN TWO NODES           │
├──────────────────────────────────────────────────────┤
│ APPROACH: Two Independent Graph Traversals           │
│                                                      │
│ STEP 1: Calculate distances from node1.              │
│         Store distances in distNode1[].              │
│                                                      │
│ STEP 2: Calculate distances from node2.              │
│         Store distances in distNode2[].              │
│                                                      │
│ STEP 3: Stop traversal when:                         │
│         • node == -1 (no outgoing edge).             │
│         • dist[node] != -1 (already visited).        │
│         No separate visited array is required.       │
│                                                      │
│ STEP 4: Iterate over all nodes and check whether     │
│         both distNode1[i] and distNode2[i] are       │
│         not -1 (common reachable node).              │
│                                                      │
│ STEP 5: Calculate the maximum of both distances:     │
│         maxDistance = max(distNode1[i],              │
│                            distNode2[i])             │
│                                                      │
│ STEP 6: Update answer if maxDistance is smaller      │
│         than the current minimum distance.           │
│                                                      │
├──────────────────────────────────────────────────────┤
│ KEY OBSERVATIONS                                     │
│                                                      │
│ • Each node has at most ONE outgoing edge.           │
│ • Only one path is possible from each starting node. │
│ • Cycles are handled using the distance array.       │
│ • -1 represents an unreachable node.                 │
│ • Strict < preserves the smallest index on ties.     │
│                                                      │
├──────────────────────────────────────────────────────┤
│ FORMULA                                              │
│                                                      │
│ Answer = node i minimizing:                          │
│          max(distNode1[i], distNode2[i])             │
│                                                      │
│ TIME COMPLEXITY:  O(n)                               │
│ SPACE COMPLEXITY: O(n)                               │
│                                                      │
│ KEY IDEA: Find common reachable nodes and choose     │
│           the one with the minimum maximum distance. │
└──────────────────────────────────────────────────────┘

*/

*******************************************APPROACH 2nd(BFS)***********************************************************


class Solution {// TIME COMPLEXITY:  O(n)                     SPACE COMPLEXITY: O(n)
public:
    // BFS to calculate the distance of every reachable node
    // from the given starting node.
    void bfs(int node, vector<int>& edges, vector<int>& distNode)
    {
        queue<int> q;

        // Push the starting node into the queue.
        q.push(node);

        // Distance of the starting node from itself is 0.
        distNode[node] = 0;

        // Continue until the queue becomes empty.
        while(!q.empty())
        {
            // Get the front node and remove it from the queue.
            int node = q.front();
            q.pop();

            // Find the outgoing neighbor of the current node.
            int neighborNode = edges[node];

            // Check two conditions:
            // 1. neighborNode != -1: A valid outgoing edge exists.
            // 2. distNode[neighborNode] == -1: Neighbor is not visited.
            //
            // The distance array itself acts as the visited array.
            if(neighborNode != -1 && distNode[neighborNode] == -1)
            {
                // Distance of the neighbor is one more than
                // the distance of the current node.
                distNode[neighborNode] = distNode[node] + 1;

                // Push the neighbor into the queue for traversal.
                q.push(neighborNode);
            }

            // If the neighbor is -1, we have reached the end.
            // If already visited, we stop exploring that path.
            // This also prevents infinite traversal in cycles.
        }
    }

    int closestMeetingNode(vector<int>& edges, int node1, int node2) {
        int n = edges.size();

        // Stores distances of all nodes reachable from node1.
        // -1 means the node is not reachable from node1.
        vector<int> distNode1(n, -1);

        // Stores distances of all nodes reachable from node2.
        // -1 means the node is not reachable from node2.
        vector<int> distNode2(n, -1);

        // Calculate distances using BFS from node1.
        bfs(node1, edges, distNode1);

        // Calculate distances using BFS from node2.
        bfs(node2, edges, distNode2);

        int ans = -1;               // Stores the closest meeting node.
        int minDistance = INT_MAX;   // Stores minimum maximum distance.

        // Iterate through every node to find a common reachable node.
        for(int i = 0; i < n; i++)
        {
            // A node is a valid meeting node only if
            // it is reachable from BOTH node1 and node2.
            if(distNode1[i] != -1 && distNode2[i] != -1)
            {
                // Calculate the maximum distance from both starting nodes.
                // We need to minimize this maximum distance.
                int maxDistance = max(distNode1[i], distNode2[i]);

                // If the current maximum distance is smaller
                // than the previously found minimum, update the answer.
                if(maxDistance < minDistance)
                {
                    minDistance = maxDistance;
                    ans = i;
                }

                // Strictly using < instead of <= ensures that
                // the smallest index is selected when distances tie.
                // This works because we iterate from index 0 to n-1.
            }
        }

        // Return the closest meeting node.
        // If no common reachable node exists, return -1.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│          FIND CLOSEST NODE - BFS APPROACH            │
├──────────────────────────────────────────────────────┤
│ APPROACH: Two Independent BFS Traversals             │
│                                                      │
│ STEP 1: Create two distance arrays initialized to -1.│
│         distNode1[] → Distances from node1.          │
│         distNode2[] → Distances from node2.          │
│                                                      │
│ STEP 2: Run BFS from node1 and node2 separately.     │
│         • Push starting node into the queue.         │
│         • Set starting node distance = 0.            │
│                                                      │
│ STEP 3: Process the current node.                    │
│         • Get neighbor using edges[node].            │
│         • Check neighbor != -1.                      │
│         • Check distNode[neighbor] == -1.            │
│         • Update distance and push neighbor.         │
│                                                      │
│ DISTANCE FORMULA:                                    │
│ distNode[neighbor] = distNode[node] + 1              │
│                                                      │
│ STEP 4: Find common reachable nodes.                 │
│         Both distance values must not be -1.         │
│                                                      │
│ STEP 5: Calculate maximum distance.                  │
│         maxDistance = max(distNode1[i],              │
│                            distNode2[i])             │
│                                                      │
│ STEP 6: Select node with minimum maximum distance.   │
│         Use < instead of <= to preserve the          │
│         smallest index when distances are equal.     │
│                                                      │
├──────────────────────────────────────────────────────┤
│ KEY OBSERVATIONS                                     │
│                                                      │
│ • -1 means unreachable / not visited.                │
│ • Distance array itself acts as visited array.       │
│ • Prevents infinite traversal in cycles.             │
│ • Each node has at most one outgoing edge.           │
│ • No common reachable node → return -1.              │
│                                                      │
├──────────────────────────────────────────────────────┤
│ FORMULA                                              │
│ Answer = node i minimizing:                          │
│          max(distNode1[i], distNode2[i])             │
│                                                      │
│ TIME COMPLEXITY:  O(n)                               │
│ SPACE COMPLEXITY: O(n)                               │
│                                                      │
│ NOTE: BFS works, but simple iterative traversal      │
│       is sufficient because each node has only       │
│       one outgoing edge.                             │
└──────────────────────────────────────────────────────┘

*/
