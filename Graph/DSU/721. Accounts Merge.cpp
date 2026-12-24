
// TIME COMPLEXITY : O(N + E·α(N) + U·α(N) + U log U)                SPACE COMPLEXITY : O(N + U)
class DSU
{
public:
    vector<int> parent;
    vector<int> rank;

    // Initially, every account is an individual component.
    DSU(int n)
    {
        parent.resize(n);
        rank.resize(n, 0);

        // Every node is initially its own parent.
        for(int i = 0; i < n; i++)
        {
            parent[i] = i;
        }
    }

    // Finds the ultimate parent (representative) of a node.
    int find(int node)
    {
        // If a node is its own parent, it is the ultimate parent.
        if(parent[node] == node)
        {
            return node;
        }

        // Path Compression:
        // Directly connect the current node to its ultimate parent.
        // This makes future find operations faster.
        return parent[node] = find(parent[node]);
    }

    // Connects the components containing accounts u and v.
    void unionSet(int u, int v)
    {
        // Find the ultimate parent of both accounts.
        int rootU = find(u);
        int rootV = find(v);

        // Both accounts already belong to the same component.
        if(rootU == rootV) return;

        // Union by Rank:
        // Attach the smaller-rank tree below the larger-rank tree.
        if(rank[rootU] < rank[rootV])
        {
            parent[rootU] = rootV;
        }
        else if(rank[rootU] > rank[rootV])
        {
            parent[rootV] = rootU;
        }
        else
        {
            // If both ranks are equal, attach rootV below rootU.
            parent[rootV] = rootU;

            // Increase the rank because the resulting tree height
            // may have increased.
            rank[rootU]++;
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) 
    {
        int n = accounts.size();

        // Create DSU with n nodes.
        // Each node represents one account.
        DSU dsu(n);

        // Stores:
        // email -> account index where this email was first found.
        unordered_map<string, int> mp;

        // STEP 1: Connect accounts having common emails.
        for(int i = 0; i < n; i++)
        {
            // Index 0 contains the name.
            // Emails start from index 1.
            for(int j = 1; j < accounts[i].size(); j++)
            {
                string email = accounts[i][j];

                // Check whether this email has been encountered before.
                if(mp.find(email) == mp.end())
                {
                    // First occurrence of this email.
                    // Store the current account index.
                    mp[email] = i;
                }
                else
                {
                    // Email already exists in another account.
                    // Therefore, both accounts belong to the same person.
                    // Connect their components using DSU.
                    dsu.unionSet(i, mp[email]);
                }
            }
        }

        // STEP 2: Group all unique emails by their ultimate parent.

        // Each index represents a possible DSU component.
        // Emails belonging to the same component will be stored
        // in the vector corresponding to its ultimate parent.
        vector<vector<string>> mergedMail(n);

        // Iterate over every unique email in the HashMap.
        for(auto &it : mp)
        {
            string email = it.first;

            // Account index where this email was first encountered.
            int node = it.second;

            // Find the ultimate parent of this account.
            // This identifies the component to which the email belongs.
            int parent = dsu.find(node);

            // Store the email inside its component.
            mergedMail[parent].push_back(email);
        }

        // STEP 3: Build the final merged accounts.
        vector<vector<string>> ans;

        for(int i = 0; i < n; i++)
        {
            // If this component has no emails, skip it.
            // This can happen for accounts that have no emails
            // or accounts that are not ultimate parents.
            if(mergedMail[i].empty()) continue;

            // Sort all emails alphabetically as required.
            sort(mergedMail[i].begin(), mergedMail[i].end());

            vector<string> temp;

            // The ultimate parent's account name represents
            // the name of this merged component.
            temp.push_back(accounts[i][0]);

            // Add all sorted emails to the current account.
            for(auto &email : mergedMail[i])
            {
                temp.push_back(email);
            }

            // Add this completed merged account to the answer.
            ans.push_back(temp);
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│           LEETCODE 721 – ACCOUNTS MERGE              │
├──────────────────────────────────────────────────────┤
│ Approach: DSU + HashMap + Sorting                    │
├──────────────────────────────────────────────────────┤
│ 1. INITIALIZE DSU                                    │
│    • Each account index is a DSU node.               │
│    • parent[i] = i, rank[i] = 0.                     │
│                                                      │
│ 2. CONNECT ACCOUNTS                                  │
│    • HashMap stores: email → account index.          │
│    • Traverse emails starting from index 1.          │
│    • New email → Store in HashMap.                   │
│    • Existing email → Union(current, previous).      │
│    • Common emails connect accounts into components. │
│                                                      │
│ 3. GROUP EMAILS                                      │
│    • Traverse all unique emails in HashMap.          │
│    • Find ultimate parent using dsu.find().          │
│    • Store email in mergedMail[parent].              │
│    • Same parent means same merged account.          │
│                                                      │
│ 4. BUILD FINAL ANSWER                                │
│    • Skip empty components.                          │
│    • Sort emails alphabetically.                     │
│    • Add name using accounts[parent][0].             │
│    • Add sorted emails and push into ans.            │
├──────────────────────────────────────────────────────┤
│ DSU OPTIMIZATIONS                                    │
│    • Path Compression → Flattens the tree in find(). │
│    • Union by Rank → Attaches smaller tree below     │
│      larger tree. Increase rank only when equal.     │
├──────────────────────────────────────────────────────┤
│ TIME COMPLEXITY                                      │
│ O(N + E·α(N) + U·α(N) + U log U)                     │
│                                                      │
│ SPACE COMPLEXITY                                     │
│ O(N + U)                                             │
├──────────────────────────────────────────────────────┤
│ KEY INTUITION                                        │
│ DSU merges ACCOUNT INDICES, not email strings.       │
│ HashMap finds common emails → DSU connects accounts  │
│ → mergedMail groups emails by ultimate parent.       │
└──────────────────────────────────────────────────────┘

*/
