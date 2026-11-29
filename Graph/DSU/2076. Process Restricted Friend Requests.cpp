
class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // FIND operation:
    // Finds the ultimate parent (representative) of a person.
    int find(int x)
    {
        // If a node is its own parent, it is the root.
        if(parent[x] == x)
        {
            return x;
        }

        // Path Compression:
        // Directly connect the node to its ultimate parent
        // to make future find operations faster.
        return parent[x] = find(parent[x]);
    }

    // UNION operation:
    // Merges the groups containing x and y.
    void Union(int x, int y)
    {
        // Find the ultimate parents of both nodes.
        int xParent = find(x);
        int yParent = find(y);

        // If both have the same parent, they are already
        // in the same connected group. No merge is needed.
        if(xParent == yParent)
        {
            return;
        }

        // Union by Rank:
        // Attach the smaller-rank tree under the larger-rank tree.
        if(rank[xParent] > rank[yParent])
        {
            parent[yParent] = xParent;
        }
        else if(rank[xParent] < rank[yParent])
        {
            parent[xParent] = yParent;
        }
        else
        {
            // If both ranks are equal, attach one tree under the other.
            parent[xParent] = yParent;

            // Increase the rank because the height may increase.
            rank[yParent]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests)
    {
        // Initially, every person belongs to their own group.
        parent.resize(n);
        rank.resize(n, 0);

        for(int i = 0; i < n; i++)
        {
            parent[i] = i;
        }

        // Stores whether each friend request is accepted or rejected.
        vector<bool> ans;

        // Process each friend request one by one.
        for(auto &req : requests)
        {
            int u = req[0];
            int v = req[1];

            // Find the current groups of both people.
            int rootU = find(u);
            int rootV = find(v);

            bool canFriends = true;

            // If both people already belong to the same group,
            // their request is automatically accepted.
            if(rootU != rootV)
            {
                // Check every restriction before merging their groups.
                for(auto &restriction : restrictions)
                {
                    // Find the current groups of the restricted people.
                    int rootX = find(restriction[0]);
                    int rootY = find(restriction[1]);

                    // Check whether merging rootU and rootV
                    // would put both restricted people in the same group.
                    //
                    // Case 1: rootU matches rootX and rootV matches rootY.
                    // Case 2: rootU matches rootY and rootV matches rootX.
                    if((rootU == rootX && rootV == rootY) ||
                       (rootU == rootY && rootV == rootX))
                    {
                        // The restriction would be violated.
                        canFriends = false;
                        break;
                    }
                }

                // If no restriction is violated, merge both groups.
                if(canFriends)
                {
                    Union(u, v);
                }
            }

            // Store whether this request was accepted or rejected.
            ans.push_back(canFriends);
        }

        // Return the result of all friend requests.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│ Process Restricted Friend Requests             │
├────────────────────────────────────────────────┤
│ Approach: DSU (Union-Find)                     │
│                                                │
│ Key Idea:                                      │
│ Merge two groups only if doing so does not     │
│ violate any given restriction.                 │
│                                                │
│ 1. Initialize parent[i] = i.                   │
│ 2. Find roots of requested persons.            │
│ 3. If roots are same, accept the request.      │
│ 4. Check all restrictions using find().        │
│ 5. If restriction is violated, reject.         │
│ 6. Otherwise, merge using Union by Rank.       │
│ 7. Store result for every request.             │
│                                                │
│ Optimization:                                  │
│ Path Compression + Union by Rank               │
│                                                │
│ Time:  O(N + Q × R × α(N))                     │
│ Space: O(N + Q)                                │
│ Extra: O(N)                                    │
└────────────────────────────────────────────────┘

*/
