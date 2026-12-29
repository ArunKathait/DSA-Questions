
class Solution {// Time:  O(N)                         Space: O(W), worst O(N)
public:
    int deepestLeavesSum(TreeNode* root) {

        // If the tree is empty, return 0
        if(root == NULL)
        {
            return 0;
        }

        // Queue is used for level order traversal (BFS)
        queue<TreeNode*> q;

        // Push the root node into the queue
        q.push(root);

        int sum = 0;

        // Continue until all levels have been processed
        while(!q.empty())
        {
            // Get the number of nodes present at the current level
            int size = q.size();

            // Reset sum because we need the sum of the current level only
            sum = 0;

            // Process all nodes belonging to the current level
            while(size--)
            {
                // Get the front node and remove it from the queue
                auto node = q.front();
                q.pop();

                // Add the current node's value to the level sum
                sum += node->val;

                // If the left child exists, add it to the queue
                if(node->left)
                {
                    q.push(node->left);
                }

                // If the right child exists, add it to the queue
                if(node->right)
                {
                    q.push(node->right);
                }
            }

            // After this inner loop, the current level is completely processed.
            // The next iteration processes the next level.
        }

        // When BFS finishes, sum contains the sum of the deepest level
        return sum;
    }
};

/*

┌──────────────────────────────────────────────────┐
│           1302. DEEPEST LEAVES SUM               │
├──────────────────────────────────────────────────┤
│ Approach: BFS (Level Order Traversal)            │
│                                                  │
│ Problem:                                         │
│ Find the sum of all nodes present at the         │
│ deepest (last) level of a binary tree.           │
│                                                  │
│ KEY IDEA:                                        │
│ Process the tree level by level using a queue.   │
│ Keep updating sum for every level.               │
│ The last level's sum will be our answer.         │
│                                                  │
│ ALGORITHM:                                       │
│ 1. Push root into the queue.                     │
│ 2. Run BFS until the queue becomes empty.        │
│ 3. Store q.size() in size to get the number      │
│    of nodes at the current level.                │
│ 4. Reset sum = 0 for every new level.            │
│ 5. Process exactly 'size' nodes:                 │
│    - Remove front node from queue.               │
│    - Add node->val to sum.                       │
│    - Push left and right children if they exist. │
│ 6. Repeat for the next level.                    │
│ 7. Return sum after BFS finishes.                │
│                                                  │
│ WHY DOES IT WORK?                                │
│ BFS visits levels from top to bottom.            │
│ Every iteration calculates the sum of one level. │
│ The final iteration processes the deepest level. │
│                                                  │
│ IMPORTANT:                                       │
│ size = q.size() → Number of nodes in this level. │
│ sum = 0        → Reset sum for the new level.    │
│ while(size--)  → Process only current-level nodes│
│                                                  │
│ COMPLEXITY:                                      │
│ Time:  O(N) — Every node is visited once.        │
│ Space: O(W) — Queue stores a level's nodes.      │
│        Worst case O(N).                          │
│                                                  │
│ PATTERN: BFS + Level Order Traversal             │
└──────────────────────────────────────────────────┘

*/
