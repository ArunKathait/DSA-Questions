
class Solution {// Time Complexity: O(N)              Space Complexity: O(log N)
public:
    int solve(TreeNode *root, int &ans)
    {
        // Base case:
        // If the node is NULL, return INT_MIN.
        // This ensures that a leaf node can be dominant
        // because its value will be greater than INT_MIN.
        if(root == NULL)
        {
            return INT_MIN;
        }

        // First, find the maximum value in the left subtree.
        int leftMax = solve(root->left, ans);

        // Next, find the maximum value in the right subtree.
        int rightMax = solve(root->right, ans);

        // Check whether the current node is greater than
        // or equal to the maximum values of both subtrees.
        //
        // If true, the current node is the maximum
        // in its entire subtree, so it is dominant.
        if(root->val >= leftMax && root->val >= rightMax)
        {
            ans++;
        }

        // Return the maximum value among:
        // 1. Current node
        // 2. Maximum value in left subtree
        // 3. Maximum value in right subtree
        //
        // This maximum will be used by the parent node
        // to determine whether the parent is dominant.
        return max({root->val, leftMax, rightMax});
    }

    int countDominantNodes(TreeNode* root) {

        // If the tree is empty, there are no dominant nodes.
        if(root == NULL)
        {
            return 0;
        }

        // Stores the total number of dominant nodes.
        int ans = 0;

        // Start DFS traversal from the root.
        // ans is passed by reference so every recursive
        // call updates the same answer variable.
        solve(root, ans);

        // Return the total count of dominant nodes.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│             DOMINANT TREE NODES                │
├────────────────────────────────────────────────┤
│ Approach: Postorder DFS (Left → Right → Root)  │
│                                                │
│ Problem:                                       │
│ Count nodes whose value is >= every value      │
│ present in their own subtree.                  │
│                                                │
│ KEY IDEA:                                      │
│ Instead of checking the complete subtree       │
│ separately for every node, calculate and       │
│ return the maximum value of each subtree.      │
│                                                │
│ STEP-BY-STEP:                                  │
│                                                │
│ 1. Base Case:                                  │
│    If root == NULL, return INT_MIN.            │
│    This allows leaf nodes to be dominant.      │
│                                                │
│ 2. Find Left Maximum:                          │
│    leftMax = solve(root->left, ans)            │
│                                                │
│ 3. Find Right Maximum:                         │
│    rightMax = solve(root->right, ans)          │
│                                                │
│ 4. Check Dominant Condition:                   │
│    If root->val >= leftMax AND                 │
│       root->val >= rightMax                    │
│                                                │
│    Then current node is the maximum in its     │
│    entire subtree, so increment ans.           │
│                                                │
│ 5. Return Subtree Maximum:                     │
│    max(root->val, leftMax, rightMax)           │
│                                                │
│ WHY RETURN MAXIMUM?                            │
│ The parent needs to know the maximum value     │
│ present in its child's subtree to decide       │
│ whether the parent itself is dominant.         │
│                                                │
├────────────────────────────────────────────────┤
│ EXAMPLE:                                       │
│                                                │
│              5                                 │
│            /   \                               │
│           3     8                              │
│          / \   / \                             │
│         2   4 7   6                            │
│                                                │
│ Node 2 → Dominant (leaf node)                  │
│ Node 4 → Dominant (leaf node)                  │
│ Node 3 → Not dominant (4 > 3)                  │
│ Node 7 → Dominant (leaf node)                  │
│ Node 6 → Dominant (leaf node)                  │
│ Node 8 → Dominant (8 >= 7 and 6)               │
│ Node 5 → Not dominant (8 > 5)                  │
│                                                │
│ Final Answer = 5                               │
├────────────────────────────────────────────────┤
│ WHY POSTORDER?                                 │
│ First calculate the maximum of both children.  │
│ Only then can we check the current node.       │
│                                                │
│ Time Complexity:  O(N)                         │
│ Each node is visited exactly once.             │
│                                                │
│ Space Complexity: O(log N)                     │
│ Recursion stack = tree height.                 │
│ Complete binary tree height = O(log N).        │
└────────────────────────────────────────────────┘

*/
