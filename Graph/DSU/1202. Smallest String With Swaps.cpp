
class Solution {//  Time:  O(n + m * α(n) + n log n)               Space: O(n)
public:
    vector<int> parent;
    vector<int> rank;

    // Find the ultimate parent (root) of a node.
    int find(int node)
    {
        // If the node is its own parent, it is the root.
        if(parent[node] == node)
        {
            return node;
        }

        // Path Compression:
        // Directly connect the node to its ultimate parent.
        // This makes future find operations faster.
        return parent[node] = find(parent[node]);
    }

    // Merge the two components containing u and v.
    void Union(int u, int v)
    {
        // Find the ultimate parents of both nodes.
        int parentU = find(u);
        int parentV = find(v);

        // If both nodes already belong to the same component,
        // no merging is required.
        if(parentU == parentV)
        {
            return;
        }

        // Union by Rank:
        // Attach the smaller-rank tree below the larger-rank tree.
        if(rank[parentU] > rank[parentV])
        {
            parent[parentV] = parentU;
        }
        else if(rank[parentU] < rank[parentV])
        {
            parent[parentU] = parentV;
        }
        else
        {
            // If both ranks are equal, attach one tree below the other.
            parent[parentU] = parentV;

            // Increase the rank of the new root.
            rank[parentV]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();

        // Initialize parent and rank arrays.
        parent.resize(n, 0);
        rank.resize(n, 0);

        // Initially, every index belongs to its own component.
        for(int i = 0; i < parent.size(); i++)
        {
            parent[i] = i;
        }

        // Merge indices that can be swapped with each other.
        for(auto &p : pairs)
        {
            Union(p[0], p[1]);
        }

        // Stores all indices belonging to the same component.
        // Key   = Ultimate parent (root).
        // Value = Indices belonging to that component.
        unordered_map<int, vector<int>> ump;

        // Group indices according to their ultimate parent.
        for(int i = 0; i < n; i++)
        {
            int root = find(i);

            ump[root].push_back(i);
        }

        // Process each connected component independently.
        for(auto &[root, indices] : ump)
        {
            string chars;

            // Collect all characters present at these indices.
            for(auto &index : indices)
            {
                chars += s[index];
            }

            // Sort the collected characters in ascending order.
            sort(chars.begin(), chars.end());

            // Place the sorted characters back into their
            // corresponding indices in ascending index order.
            for(int k = 0; k < indices.size(); k++)
            {
                int idx = indices[k];

                s[idx] = chars[k];
            }
        }

        // Return the lexicographically smallest possible string.
        return s;
    }
};

/*

┌────────────────────────────────────────────────────┐
│ Smallest String With Swaps (LeetCode 1202)         │
├────────────────────────────────────────────────────┤
│ Approach: DSU + Path Compression + Union by Rank   │
│                                                    │
│ Key Idea:                                          │
│ 1. Initially, every index is its own component.    │
│ 2. Use Union() to connect swappable indices.       │
│ 3. Use find() to identify the ultimate parent.     │
│ 4. Group indices having the same parent.           │
│ 5. Collect characters from each connected group.   │
│ 6. Sort characters and place them back at          │
│    their corresponding indices in sorted order.    │
│                                                    │
│ DSU Optimizations:                                 │
│ - find()  -> Find ultimate parent                  │
│ - Union() -> Merge two components                  │
│                                                    │
│ Time Complexity:                                   │
│ O(n + m * α(n) + n log n)                          │
│                                                    │
│ Space Complexity: O(n)                             │
│                                                    │
│ Extra Space:                                       │
│ O(n) for parent, rank, map, and temporary strings  │
│                                                    │
│ n = Length of string                               │
│ m = Number of swap pairs                           │
│ α(n) = Inverse Ackermann Function                  │
└────────────────────────────────────────────────────┘

*/
