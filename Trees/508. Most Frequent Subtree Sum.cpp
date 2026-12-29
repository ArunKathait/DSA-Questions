
class Solution {// Time: O(N) Average              Space: O(N) HashMap + O(H) Recursion Stack 
public:
    int solve(TreeNode *root, unordered_map<int,int> &ump, int &maxi)
    {
        // Base case: If the node is NULL, its subtree sum is 0.
        if(root == NULL)
        {
            return 0;
        }

        int sum = 0;

        // Step 1: Calculate the sum of the left subtree.
        int leftSide = solve(root->left, ump, maxi);

        // Step 2: Calculate the sum of the right subtree.
        int rightSide = solve(root->right, ump, maxi);

        // Step 3: Calculate the current subtree sum.
        // Current subtree sum = Root value + Left subtree sum + Right subtree sum.
        sum += root->val + (leftSide + rightSide);

        // Step 4: Store the frequency of this subtree sum.
        // If this sum already exists, increment its frequency.
        ump[sum]++;

        // Step 5: Keep track of the maximum frequency found so far.
        maxi = max(maxi, ump[sum]);

        // Step 6: Return the current subtree sum to the parent node.
        return sum;
    }

    vector<int> findFrequentTreeSum(TreeNode* root) {
        vector<int> ans;

        // If the tree is empty, return an empty answer.
        if(root == NULL)
        {
            return ans;
        }

        // HashMap stores:
        // Key   = Subtree sum
        // Value = Frequency of that subtree sum.
        unordered_map<int,int> ump;

        // Stores the maximum frequency of any subtree sum.
        int maxi = 0;

        // Calculate subtree sums and their frequencies.
        solve(root, ump, maxi);

        // Step 7: Collect all subtree sums having maximum frequency.
        for(auto &it : ump)
        {
            if(it.second == maxi)
            {
                ans.push_back(it.first);
            }
        }

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────┐
│          508. MOST FREQUENT SUBTREE SUM          │
├──────────────────────────────────────────────────┤
│ APPROACH: Postorder DFS + HashMap                │
├──────────────────────────────────────────────────┤
│ CORE IDEA:                                       │
│                                                  │
│ A subtree sum = Sum of all nodes in that subtree.│
│                                                  │
│ 1. Use Postorder: Left → Right → Root.           │
│ 2. Recursively calculate left subtree sum.       │
│ 3. Recursively calculate right subtree sum.      │
│ 4. Calculate current subtree sum:                │
│                                                  │
│    sum = root->val + leftSide + rightSide        │
│                                                  │
│ 5. Store its frequency: ump[sum]++.              │
│ 6. Update maximum frequency:                     │
│    maxi = max(maxi, ump[sum])                    │
│ 7. Return sum to the parent node.                │
│ 8. After DFS, collect sums having frequency      │
│    equal to maxi.                                │
├──────────────────────────────────────────────────┤
│ WHY POSTORDER?                                   │
│ We need both children's subtree sums before      │
│ calculating the current node's subtree sum.      │
├──────────────────────────────────────────────────┤
│ WHY HASHMAP?                                     │
│ Key   = Subtree sum                              │
│ Value = Number of times that sum occurs.         │
│                                                  │
│ WHY maxi BY REFERENCE?                           │
│ To maintain the maximum frequency across all     │
│ recursive calls using one shared variable.       │
├──────────────────────────────────────────────────┤
│ EXAMPLE:                                         │
│                                                  │
│        5                                         │
│       / \                                        │
│      2  -3                                       │
│     / \                                          │
│    2   4                                         │
│                                                  │
│ Subtree sums:                                    │
│ 2 → 2                                            │
│ 4 → 4                                            │
│ 2 → 8  (2 + 2 + 4)                               │
│ -3 → -3                                          │
│ 5 → 10 (5 + 8 - 3)                               │
│                                                  │
│ Each sum occurs once, so all are answers.        │
├──────────────────────────────────────────────────┤
│ COMPLEXITY:                                      │
│ Time:  O(N) average — Visit every node once.     │
│ Space: O(N) — HashMap + O(H) recursion stack.    │
├──────────────────────────────────────────────────┤
│ PATTERN: Tree DFS + Postorder + Subtree Sum      │
│          + Frequency Counting                    │
└──────────────────────────────────────────────────┘

*/
