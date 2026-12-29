*************************************************APPROACH 1st(BRUTE FORCE)**************************************************

class Solution {// TIME:  O((N+M) log(N+M))                           SPACE: O(N+M)
public:
    void preorder(TreeNode *root, vector<int>& ans)
    {
        // Base case: If the current node is NULL,
        // there is nothing to process.
        if(root == NULL)
        {
            return;
        }

        // Step 1: Visit the current node (Root).
        // Store its value in the answer array.
        ans.push_back(root->val);

        // Step 2: Traverse the left subtree.
        preorder(root->left, ans);

        // Step 3: Traverse the right subtree.
        preorder(root->right, ans);
    }

    vector<int> getAllElements(TreeNode* root1, TreeNode* root2) {

        // Stores all elements from both BSTs.
        vector<int> ans;

        // Step 1: Collect all nodes from the first BST.
        // Preorder traversal: Root -> Left -> Right.
        preorder(root1, ans);

        // Step 2: Collect all nodes from the second BST.
        preorder(root2, ans);

        // Step 3: Sort all collected elements
        // because preorder traversal does not guarantee sorted order.
        sort(ans.begin(), ans.end());

        // Step 4: Return elements in ascending order.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────┐
│        1305. ALL ELEMENTS IN TWO BSTs              │
├────────────────────────────────────────────────────┤
│ APPROACH: Preorder Traversal + Sorting             │
├────────────────────────────────────────────────────┤
│ CORE IDEA:                                         │
│                                                    │
│ 1. Perform Preorder traversal on BST1.             │
│    (Root → Left → Right)                           │
│                                                    │
│ 2. Store every visited node's value in ans.        │
│                                                    │
│ 3. Perform Preorder traversal on BST2.             │
│    Store its values in the same ans vector.        │
│                                                    │
│ 4. Now ans contains all elements from both BSTs,   │
│    but they are NOT necessarily sorted.            │
│                                                    │
│ 5. Apply sort(ans.begin(), ans.end()) to arrange   │
│    all elements in ascending order.                │
│                                                    │
│ 6. Return the sorted array.                        │
├────────────────────────────────────────────────────┤
│ WHY PREORDER?                                      │
│ It visits every node exactly once and collects     │
│ all values from both binary search trees.          │
│                                                    │
│ WHY SORTING?                                       │
│ Preorder does not guarantee sorted order.          │
│ Sorting arranges all collected values in           │
│ ascending order, including duplicates.             │
├────────────────────────────────────────────────────┤
│ EXAMPLE:                                           │
│ BST1 Preorder = [2, 1, 4]                          │
│ BST2 Preorder = [1, 0, 3]                          │
│                                                    │
│ Combined = [2, 1, 4, 1, 0, 3]                      │
│ Sorted   = [0, 1, 1, 2, 3, 4]                      │
├────────────────────────────────────────────────────┤
│ TIME COMPLEXITY:                                   │
│ O(N + M)       → Collect elements from both trees. │
│ O(K log K)     → Sort all K elements.              │
│ Total: O((N+M) log(N+M))                           │
│                                                    │
│ SPACE COMPLEXITY: O(N+M)                           │
│ Stores all elements in the answer vector.          │
│ Recursion stack additionally takes O(H1 + H2).     │
├────────────────────────────────────────────────────┤
│ PATTERN: Binary Tree + Preorder + Sorting          │
└────────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd(OPTIMAL)*****************************************************

class Solution {// TIME COMPLEXITY: O(N + M)                    SPACE COMPLEXITY: O(N + M)
public:
    void inorder(TreeNode *root, vector<int>& arr)
    {
        // Base case: If the current node is NULL,
        // there is no node to process.
        if(root == NULL)
        {
            return;
        }

        // Step 1: Traverse the left subtree.
        inorder(root->left, arr);

        // Step 2: Visit the current node.
        // Store its value in the array.
        arr.push_back(root->val);

        // Step 3: Traverse the right subtree.
        inorder(root->right, arr);
    }

    vector<int> getAllElements(TreeNode* root1, TreeNode* root2) {

        // Stores sorted elements of the first BST.
        vector<int> arr1;

        // Stores sorted elements of the second BST.
        vector<int> arr2;

        // Perform inorder traversal on both BSTs.
        // Inorder traversal of a BST gives sorted elements.
        inorder(root1, arr1);
        inorder(root2, arr2);

        // Stores the final merged sorted array.
        vector<int> ans;

        // Two pointers to traverse both sorted arrays.
        int i = 0;
        int j = 0;

        // Size of both arrays.
        int n = arr1.size();
        int m = arr2.size();

        // Step 1: Compare elements from both arrays.
        // Always insert the smaller element into ans.
        while(i < n && j < m)
        {
            if(arr1[i] <= arr2[j])
            {
                // arr1[i] is smaller or equal.
                // Add it and move pointer i.
                ans.push_back(arr1[i]);
                i++;
            }
            else
            {
                // arr2[j] is smaller.
                // Add it and move pointer j.
                ans.push_back(arr2[j]);
                j++;
            }
        }

        // Step 2: If elements are remaining in arr1,
        // append all of them to ans.
        while(i < n)
        {
            ans.push_back(arr1[i]);
            i++;
        }

        // Step 3: If elements are remaining in arr2,
        // append all of them to ans.
        while(j < m)
        {
            ans.push_back(arr2[j]);
            j++;
        }

        // Return the final sorted array.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────────────┐
│          1305. ALL ELEMENTS IN TWO BSTs                │
├────────────────────────────────────────────────────────┤
│ APPROACH: Inorder Traversal + Two Pointer Merge        │
├────────────────────────────────────────────────────────┤
│ STEP 1: CONVERT BOTH BSTs INTO SORTED ARRAYS           │
│                                                        │
│ • Perform inorder traversal (Left → Root → Right).     │
│ • Store BST1 elements in arr1 and BST2 in arr2.        │
│ • Inorder of BST always produces sorted elements       │
│   because BST follows Left < Root < Right.             │
│                                                        │
│ STEP 2: MERGE BOTH SORTED ARRAYS                       │
│                                                        │
│ • Initialize two pointers: i = 0, j = 0.               │
│ • i tracks the current element in arr1.                │
│ • j tracks the current element in arr2.                │
│ • Compare arr1[i] and arr2[j].                         │
│ • Add the smaller element to the answer array.         │
│ • Move only the pointer of the selected element.       │
│ • Continue until either array is completely traversed. │
│                                                        │
│ STEP 3: HANDLE REMAINING ELEMENTS                      │
│                                                        │
│ • If i < n, append all remaining arr1 elements.        │
│ • If j < m, append all remaining arr2 elements.        │
│ • No sorting is needed because remaining elements      │
│   are already in ascending order.                      │
├────────────────────────────────────────────────────────┤
│ DRY RUN:                                               │
│                                                        │
│ arr1 = [1, 2, 4]                                       │
│ arr2 = [0, 1, 3]                                       │
│                                                        │
│ Compare 1 and 0 → Take 0                               │
│ Compare 1 and 1 → Take 1                               │
│ Compare 2 and 1 → Take 1                               │
│ Compare 2 and 3 → Take 2                               │
│ Compare 4 and 3 → Take 3                               │
│ Append remaining 4                                     │
│                                                        │
│ Final Answer = [0, 1, 1, 2, 3, 4]                      │
├────────────────────────────────────────────────────────┤
│ WHY THIS APPROACH?                                     │
│                                                        │
│ • Inorder gives sorted elements without sorting.       │
│ • Two pointers merge arrays in linear time.            │
│ • Duplicate values are automatically preserved.        │
│ • No need to sort the combined array again.            │
├────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                            │
│                                                        │
│ Inorder Traversal = O(N + M)                           │
│ Two Pointer Merge = O(N + M)                           │
│ Total Time        = O(N + M)                           │
│                                                        │
│ Space = O(N + M) for arrays and output.                │
│ Recursion Stack = O(H1 + H2).                          │
├────────────────────────────────────────────────────────┤
│ PATTERN: BST → Inorder → Sorted Arrays → Merge         │
│                                                        │
│ INTERVIEW KEY:                                         │
│ Whenever two sorted arrays need to be combined         │
│ into one sorted array, think of Two Pointer Merge.     │
└────────────────────────────────────────────────────────┘

*/
