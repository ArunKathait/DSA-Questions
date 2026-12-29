
class Solution {// Time: O(N)                             Space: O(H)
public:
    int solve(TreeNode *root, int &ans)
    {
        // Base case: If the node is NULL,
        // there is no path, so return 0.
        if(root == NULL)
        {
            return 0;
        }

        // Recursively calculate the longest
        // matching downward path in the left subtree.
        int left = solve(root->left, ans);

        // Recursively calculate the longest
        // matching downward path in the right subtree.
        int right = solve(root->right, ans);

        // These variables store the number of consecutive
        // same-value edges from the current node.
        int leftPath = 0;
        int rightPath = 0;

        // If the left child exists and has the same value
        // as the current node, we can extend the left path.
        if(root->left != NULL && root->left->val == root->val)
        {
            leftPath = left + 1;
        }

        // If the right child exists and has the same value
        // as the current node, we can extend the right path.
        if(root->right != NULL && root->right->val == root->val)
        {
            rightPath = right + 1;
        }

        // A longest path can pass through the current node
        // and combine matching paths from BOTH sides.
        // Update the global answer with this possibility.
        ans = max(ans, leftPath + rightPath);

        // Return only the longer side because the parent
        // can extend the path through this node in ONE direction.
        // We cannot return both sides to the parent.
        return max(leftPath, rightPath);
    }

    int longestUnivaluePath(TreeNode* root) {

        // An empty tree has no path.
        if(root == NULL)
        {
            return 0;
        }

        // Stores the maximum univalue path found so far.
        // Passed by reference so every recursive call
        // can update the same answer.
        int ans = 0;

        // Start DFS traversal.
        solve(root, ans);

        // Return the maximum path length in EDGES.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│ 687. LONGEST UNIVALUE PATH                           │
├──────────────────────────────────────────────────────┤
│ Approach: DFS + Postorder (Bottom-Up Tree DP)        │
│                                                      │
│ INTUITION:                                           │
│ Find the longest path where every node has the       │
│ same value. The path can start and end anywhere      │
│ in the tree.                                         │
│                                                      │
│ STEP-BY-STEP:                                        │
│                                                      │
│ 1. Recursively calculate the longest matching        │
│    downward path in the left and right subtrees.     │
│                                                      │
│ 2. Check whether the left child has the same value   │
│    as the current node.                              │
│    If yes: leftPath = left + 1                       │
│    Otherwise: leftPath = 0                           │
│                                                      │
│ 3. Similarly, check the right child.                 │
│    If yes: rightPath = right + 1                     │
│    Otherwise: rightPath = 0                          │
│                                                      │
│ 4. UPDATE GLOBAL ANSWER:                             │
│    ans = max(ans, leftPath + rightPath)              │
│                                                      │
│    Why? A complete path can come from the left,      │
│    pass through the current node, and go right.      │
│                                                      │
│ 5. RETURN TO PARENT:                                 │
│    return max(leftPath, rightPath)                   │
│                                                      │
│    Why? The parent can extend only ONE side.         │
│    Returning both sides would create a branching     │
│    path, which is not a valid single path.           │
├──────────────────────────────────────────────────────┤
│ IMPORTANT VARIABLES:                                 │
│                                                      │
│ left / right   = Downward path returned by children  │
│ leftPath       = Matching path through left child    │
│ rightPath      = Matching path through right child   │
│ ans            = Maximum path found in entire tree   │
├──────────────────────────────────────────────────────┤
│ KEY DIFFERENCE:                                      │
│                                                      │
│ ans = max(ans, leftPath + rightPath);                │
│      Combines BOTH sides for the complete path.      │
│                                                      │
│ return max(leftPath, rightPath);                     │
│      Returns ONE side so the parent can extend it.   │
├──────────────────────────────────────────────────────┤
│ COMPLEXITY:                                          │
│ Time: O(N) — Visit every node exactly once.          │
│ Space: O(H) — Recursive call stack.                  │
│                                                      │
│ PATTERN: Tree DP + Postorder DFS                     │
│ PATH LENGTH: Number of EDGES, not nodes.             │
└──────────────────────────────────────────────────────┘

*/
