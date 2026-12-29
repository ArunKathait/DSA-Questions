********************************************APPROACH 1st(DFS)********************************************************
class Solution {// TIME:  O(N)                                 SPACE: O(H)
public:
    // prev = maximum value encountered on the current root-to-node path
    // count = total number of good nodes (passed by reference)
    int solve(TreeNode *root, int prev, int &count)
    {
        // Base case: If node is NULL, stop recursion
        if(root == NULL)
        {
            return 0;
        }

        // A node is good if its value is >= maximum value
        // encountered so far on the path from root
        if(root->val >= prev)
        {
            count++;

            // Update maximum value for the current path
            prev = root->val;
        }

        // Recursively traverse the left subtree
        // prev is passed by value, so changes stay within this path
        solve(root->left, prev, count);

        // Recursively traverse the right subtree
        // It receives the maximum value from its parent path
        solve(root->right, prev, count);

        // Return count (the shared count is updated by reference)
        return count;
    }

    int goodNodes(TreeNode* root) {

        // If the tree is empty, there are no good nodes
        if(root == NULL)
        {
            return 0;
        }

        // Initially, no node has been visited.
        // INT_MIN ensures even a negative root can be good.
        int prev = INT_MIN;

        // Stores the total number of good nodes
        int count = 0;

        // Start DFS from the root
        solve(root, prev, count);

        // Return the total number of good nodes
        return count;
    }
};

/*

┌────────────────────────────────────────────────────┐
│          1448. COUNT GOOD NODES IN BINARY TREE     │
├────────────────────────────────────────────────────┤
│ APPROACH: DFS (PREORDER: ROOT → LEFT → RIGHT)      │
│                                                    │
│ PROBLEM:                                           │
│ Count nodes whose value is greater than or equal   │
│ to every node value on the path from root to them. │
│                                                    │
│ CORE INTUITION:                                    │
│ Maintain the maximum value encountered so far      │
│ while moving from root to the current node.        │
│ If current node >= maximum, it is a GOOD node.     │ 
│                                                    │
│ VARIABLES:                                         │
│                                                    │
│ 1. prev (PASS BY VALUE):                           │
│    Stores maximum value on the current path.       │
│    Each recursive call gets its own copy.          │
│    Left subtree changes won't affect right.        │
│                                                    │
│ 2. count (PASS BY REFERENCE):                      │
│    Stores total number of good nodes.              │
│    All recursive calls share the same count.       │
│                                                    │
│ ALGORITHM:                                         │
│                                                    │
│ 1. BASE CASE:                                      │
│    If root == NULL, stop recursion.                │
│                                                    │
│ 2. CHECK CURRENT NODE:                             │
│    If root->val >= prev:                           │
│       count++;                                     │
│       prev = root->val;                            │
│                                                    │
│ 3. EXPLORE LEFT SUBTREE:                           │
│    solve(root->left, prev, count);                 │
│                                                    │
│ 4. EXPLORE RIGHT SUBTREE:                          │
│    solve(root->right, prev, count);                │
│                                                    │
│ 5. RETURN ANSWER:                                  │
│    Return count from goodNodes().                  │
│                                                    │
│ EXAMPLE:                                           │
│             3                                      │
│            / \                                     │
│           1   4                                    │
│          /   / \                                   │
│         3   1   5                                  │
│                                                    │
│ Good nodes: 3, 3, 4, 5                             │
│ Answer = 4                                         │
│                                                    │
│ INITIALIZATION:                                    │
│ prev = INT_MIN  (Root is always good)              │
│ count = 0                                          │
│                                                    │
│ COMPLEXITY:                                        │
│ Time  : O(N) – Visit every node exactly once.      │
│ Space : O(H) – Recursive call stack.               │
│         Balanced: O(log N), Skewed: O(N).          │
│                                                    │
│ PATTERN TO REMEMBER:                               │
│ TREE DFS + PATH MAXIMUM + SHARED ANSWER            │
└────────────────────────────────────────────────────┘

*/

****************************************APPROACH 2nd(BFS)**************************************************************

class Solution {
public:
    int goodNodes(TreeNode* root) {

        if(root == NULL)
        {
            return 0;
        }

        // Store node and maximum value encountered on its path
        queue<pair<TreeNode*, int>> q;

        // Initially, root has no previous maximum
        q.push({root, INT_MIN});

        int count = 0;

        while(!q.empty())
        {
            auto [node, prev] = q.front();
            q.pop();

            // Check whether current node is a good node
            if(node->val >= prev)
            {
                count++;
            }

            // Update maximum value for child nodes
            int maxi = max(prev, node->val);

            // Push left child with updated maximum
            if(node->left)
            {
                q.push({node->left, maxi});
            }

            // Push right child with updated maximum
            if(node->right)
            {
                q.push({node->right, maxi});
            }
        }

        return count;
    }
};

/*

┌──────────────────────────────────────────────┐
│       1448. COUNT GOOD NODES (BFS)           │
├──────────────────────────────────────────────┤
│ APPROACH: BFS + QUEUE + PATH MAXIMUM         │
│                                              │
│ KEY IDEA:                                    │
│ Store each node with its path maximum.       │
│                                              │
│ QUEUE:                                       │
│ pair<TreeNode*, int>                         │
│ {node, maximum_so_far}                       │
│                                              │
│ ALGORITHM:                                   │
│ 1. Push {root, INT_MIN} into queue.          │
│ 2. Pop node and its previous maximum.        │
│ 3. Check node->val >= prev.                  │
│ 4. If true, increment count.                 │
│ 5. Calculate maxi = max(prev, node->val).    │
│ 6. Push children with updated maxi.          │
│ 7. Return count after BFS finishes.          │
│                                              │
│ IMPORTANT:                                   │
│ Every node carries its own path maximum.     │
│                                              │
│ TIME:  O(N)                                  │
│ SPACE: O(W), worst case O(N)                 │
└──────────────────────────────────────────────┘

*/
