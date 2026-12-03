
class Solution {
public:
    // Perform Topological Sorting using Kahn's Algorithm (BFS).
    vector<int> topoSort(unordered_map<int,vector<int>>& adj, vector<int>& indegree)
    {
        queue<int> q;

        // Initially push all nodes having indegree 0.
        // These nodes have no dependencies.
        for(int i = 0; i < adj.size(); i++)
        {
            if(indegree[i] == 0)
            {
                q.push(i);
            }
        }

        vector<int> ans;

        while(!q.empty())
        {
            // Take the node from the front of the queue.
            auto node = q.front();
            q.pop();

            // Add the node to the topological ordering.
            ans.push_back(node);

            // Visit all neighboring nodes.
            for(auto &neighbor : adj[node])
            {
                // Remove the dependency from the neighbor.
                indegree[neighbor]--;

                // If all dependencies are completed,
                // push the neighbor into the queue.
                if(indegree[neighbor] == 0)
                {
                    q.push(neighbor);
                }
            }
        }

        // If all nodes are processed, valid topological ordering exists.
        // Otherwise, a cycle exists, so return an empty vector.
        return ans.size() == adj.size() ? ans : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {

        // STEP 1: Assign a unique group ID to every ungrouped item.
        // Each item having group -1 gets its own separate group.
        for(int i = 0; i < n; i++)
        {
            if(group[i] == -1)
            {
                group[i] = m++;
            }
        }

        // STEP 2: Create the item-level graph.
        // Nodes represent individual items.
        // Edges represent item dependencies.
        unordered_map<int,vector<int>> itemGraph;
        vector<int> itemIndegree(n, 0);

        // Initialize adjacency list for all items.
        for(int i = 0; i < n; i++)
        {
            itemGraph[i] = vector<int>();
        }

        // STEP 3: Create the group-level graph.
        // Nodes represent groups.
        // Edges represent dependencies between groups.
        unordered_map<int,vector<int>> groupGraph;
        vector<int> groupIndegree(m, 0);

        // Initialize adjacency list for all groups.
        for(int i = 0; i < m; i++)
        {
            groupGraph[i] = vector<int>();
        }

        // STEP 4: Build both graphs using beforeItems.
        for(int i = 0; i < n; i++)
        {
            // Every prev item must appear before item i.
            for(int prev : beforeItems[i])
            {
                // Add dependency in the item graph:
                // prev -> i
                itemGraph[prev].push_back(i);

                // Increase indegree of the current item.
                itemIndegree[i]++;

                // If both items belong to different groups,
                // create a dependency in the group graph.
                if(group[i] != group[prev])
                {
                    int prevItemGroup = group[prev];
                    int currentItemGroup = group[i];

                    // Previous item's group must come before
                    // the current item's group.
                    groupGraph[prevItemGroup].push_back(currentItemGroup);

                    // Increase indegree of the current group.
                    groupIndegree[currentItemGroup]++;
                }
            }
        }

        // STEP 5: Perform Topological Sort on individual items.
        // This ensures all item-level dependencies are satisfied.
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);

        // STEP 6: Perform Topological Sort on groups.
        // This ensures group-level dependencies are satisfied.
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);

        // If either graph contains a cycle,
        // a valid ordering is impossible.
        if(itemOrder.empty() || groupOrder.empty())
        {
            return {};
        }

        // STEP 7: Group items according to their item topological order.
        // Items inside each group retain their relative topological order.
        unordered_map<int,vector<int>> groupToItemsInorder;

        for(int &item : itemOrder)
        {
            int itemGroup = group[item];

            groupToItemsInorder[itemGroup].push_back(item);
        }

        // STEP 8: Build the final answer using group topological order.
        vector<int> ans;

        for(int &group : groupOrder)
        {
            // Append all items belonging to the current group.
            // Their internal order is already determined.
            ans.insert(ans.end(),groupToItemsInorder[group].begin(),
                       groupToItemsInorder[group].end());
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Sort Items by Groups – LC 1203               │
├──────────────────────────────────────────────┤
│ Approach: Two Topological Sorts (Kahn's BFS) │
│                                              │
│ Key Idea:                                    │
│ Sort items and groups separately to satisfy  │
│ both item dependencies and group ordering.   │
│                                              │
│ 1. Assign unique IDs to ungrouped items.     │
│ 2. Build Item Graph and Group Graph.         │
│ 3. Maintain separate indegree arrays.        │
│ 4. Apply TopoSort on Item Graph.             │
│ 5. Apply TopoSort on Group Graph.            │
│ 6. Group items in topological order.         │
│ 7. Construct answer using group order.       │
│                                              │
│ TC: O(N + M + E)                             │
│ SC: O(N + M + E)                             │
│                                              │
│ N = Items, M = Groups, E = Dependencies      │
└──────────────────────────────────────────────┘

*/
