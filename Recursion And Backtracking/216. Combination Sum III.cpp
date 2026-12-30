***********************************************APPROACH 1st***************************************************************

class Solution {// Time:  O(2^9)                            Space: O(9)
public:
    void solve(int num, int k, int n, vector<int>& temp, vector<vector<int>>& ans)
    {
        // If we have selected exactly k numbers
        // and their sum is equal to the target,
        // we found a valid combination.
        if(k == 0 && n == 0)
        {
            ans.push_back(temp);
            return;
        }

        // If k becomes negative, we selected more
        // numbers than required.
        // If n becomes negative, the sum exceeds the target.
        if(k < 0 || n < 0)
        {
            return;
        }

        // Numbers are available only from 1 to 9.
        // If num exceeds 9, no more numbers can be selected.
        if(num > 9)
        {
            return;
        }

        // ---------------- PICK ----------------

        // Include the current number in our combination.
        temp.push_back(num);

        // Move to the next number because
        // each number can be used only once.
        // Decrease k because we selected one number.
        // Decrease n because num contributes to the sum.
        solve(num + 1, k - 1, n - num, temp, ans);

        // Backtracking:
        // Remove the current number before exploring
        // the Not Pick possibility.
        temp.pop_back();

        // ---------------- NOT PICK ----------------

        // Skip the current number.
        // k and n remain unchanged because
        // we neither selected a number nor changed the sum.
        solve(num + 1, k, n, temp, ans);
    }

    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> ans;
        vector<int> temp;

        // Start selecting numbers from 1.
        solve(1, k, n, temp, ans);

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│          COMBINATION SUM III – PICK / NOT PICK               │
├──────────────────────────────────────────────────────────────┤
│ PROBLEM:                                                     │
│ Select exactly k distinct numbers from 1 to 9 such that      │
│ their sum equals n. Return all valid combinations.           │
│ Order does not matter and each number can be used only once. │
├──────────────────────────────────────────────────────────────┤
│ RECURSIVE PARAMETERS:                                        │
│                                                              │
│ num  → Current number we are considering (1 to 9).           │
│ k    → Number of elements still required.                    │
│ n    → Remaining sum needed to reach the target.             │
│ temp → Stores the current combination being formed.          │
│ ans  → Stores all valid combinations.                        │
├──────────────────────────────────────────────────────────────┤
│ BASE CASES:                                                  │
│                                                              │
│ 1. k == 0 && n == 0                                          │
│    → Selected exactly k numbers and achieved target sum.     │
│    → Store temp in ans and return.                           │
│                                                              │
│ 2. k < 0 || n < 0                                            │
│    → Too many numbers selected OR sum exceeded target.       │
│    → Invalid path, stop recursion.                           │
│                                                              │
│ 3. num > 9                                                   │
│    → All available numbers have been considered.             │
│    → Stop recursion.                                         │
├──────────────────────────────────────────────────────────────┤
│ TWO RECURSIVE CHOICES:                                       │
│                                                              │
│ 1. PICK CURRENT NUMBER:                                      │
│                                                              │
│    temp.push_back(num);                                      │
│    solve(num+1, k-1, n-num, temp, ans);                      │
│    temp.pop_back();                                          │
│                                                              │
│    • Include num in the current combination.                 │
│    • Move to num+1 because repetition is not allowed.        │
│    • k-1 because we selected one number.                     │
│    • n-num because the selected number contributes to sum.   │
│    • pop_back() undoes the selection (BACKTRACKING).         │
│                                                              │
│ 2. NOT PICK CURRENT NUMBER:                                  │
│                                                              │
│    solve(num+1, k, n, temp, ans);                            │
│                                                              │
│    • Skip the current number.                                │
│    • Move to num+1.                                          │
│    • k and n remain unchanged because nothing was selected.  │
├──────────────────────────────────────────────────────────────┤
│ EXAMPLE: k = 3, n = 7                                        │
│                                                              │
│    Start: num=1, k=3, n=7                                    │
│                                                              │
│    PICK 1  → temp=[1],     k=2, n=6                          │
│    PICK 2  → temp=[1,2],   k=1, n=4                          │
│    NOT 3   → temp=[1,2],   k=1, n=4                          │
│    PICK 4  → temp=[1,2,4], k=0, n=0                          │
│                                                              │
│    Valid combination = [1, 2, 4]                             │
├──────────────────────────────────────────────────────────────┤
│ WHY num + 1?                                                 │
│                                                              │
│ • Prevents selecting the same number again.                  │
│ • Maintains increasing order in every combination.           │
│ • Avoids duplicate permutations like [1,2,4] and [2,1,4].    │
├──────────────────────────────────────────────────────────────┤
│ BACKTRACKING:                                                │
│                                                              │
│ PICK → Explore that choice → pop_back() → Explore NOT PICK.  │
│                                                              │
│ pop_back() restores temp to its previous state so that       │
│ one recursive branch does not affect another branch.         │
├──────────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                                  │
│                                                              │
│ Time:  O(2^9) search branches, excluding output copying.     │
│ Space: O(9) recursion stack + temporary combination.         │
├──────────────────────────────────────────────────────────────┤
│ KEY INTUITION:                                               │
│                                                              │
│ At every number, make two decisions: PICK or NOT PICK.       │
│ PICK    → Include number and update k and n.                 │
│ NOT PICK → Skip number without updating k and n.             │
│                                                              │
│ Explore all possibilities and store only combinations        │
│ where k == 0 and n == 0.                                     │
└──────────────────────────────────────────────────────────────┘

*/

***********************************************APPROACH 2nd*************************************************************

class Solution {// Time:  O(2^9)                                           Space: O(9)
public:
    void solve(int num, int k, int n, vector<int>& temp, vector<vector<int>>& ans)
    {
        // Base case:
        // If k == 0, we have selected exactly k numbers.
        // If n == 0, the selected numbers have the required sum.
        // Store the current combination and return.
        if(k == 0 && n == 0)
        {
            ans.push_back(temp);
            return;
        }

        // Pruning:
        // If k becomes negative, we selected more numbers than required.
        // If n becomes negative, the sum has exceeded the target.
        // Such a recursive path cannot produce a valid combination.
        if(k < 0 || n < 0)
        {
            return;
        }

        // Try all available numbers from num to 9.
        // Starting from num ensures that we don't select
        // previously considered numbers again.
        for(int i = num; i <= 9; i++)
        {
            // Pick the current number and add it to our combination.
            temp.push_back(i);

            // Recursive call:
            // i + 1 -> Move to the next number (no repetition).
            // k - 1 -> One number has been selected.
            // n - i -> Subtract the selected number from target.
            solve(i + 1, k - 1, n - i, temp, ans);

            // Backtracking:
            // Remove the selected number to restore the previous state.
            // This allows us to explore other possible combinations.
            temp.pop_back();
        }
    }

    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> ans;
        vector<int> temp;

        // Start selecting numbers from 1.
        solve(1, k, n, temp, ans);

        return ans;
    }
};

/*

┌──────────────────────────────────────────────────────────┐
│       COMBINATION SUM III – BACKTRACKING                 │
├──────────────────────────────────────────────────────────┤
│ APPROACH:                                                │
│ For Loop + Recursion + Backtracking                      │
├──────────────────────────────────────────────────────────┤
│ RECURSIVE PARAMETERS:                                    │
│ num  → Starting number for the current recursive call.   │
│ k    → Number of elements still required.                │
│ n    → Remaining target sum.                             │
│ temp → Stores the current combination.                   │
│ ans  → Stores all valid combinations.                    │
├──────────────────────────────────────────────────────────┤
│ BASE CASE:                                               │
│ k == 0 && n == 0                                         │
│ → Exactly k numbers selected and target sum achieved.    │
│ → Store temp in ans.                                     │
├──────────────────────────────────────────────────────────┤
│ PRUNING:                                                 │
│ k < 0 || n < 0                                           │
│ → Too many numbers selected OR target exceeded.          │
│ → Stop the invalid recursive path.                       │
├──────────────────────────────────────────────────────────┤
│ FOR LOOP:                                                │
│ for(int i = num; i <= 9; i++)                            │
│ → Explore all possible next numbers.                     │
│ → Starting from num prevents duplicate selections.       │
├──────────────────────────────────────────────────────────┤
│ RECURSIVE CHOICE:                                        │
│ temp.push_back(i);                                       │
│ solve(i+1, k-1, n-i, temp, ans);                         │
│ temp.pop_back();                                         │
│                                                          │
│ i+1 → Move forward; each number used only once.          │
│ k-1 → One number selected.                               │
│ n-i → Update remaining target.                           │
│ pop_back() → Undo selection (BACKTRACKING).              │
├──────────────────────────────────────────────────────────┤
│ EXAMPLE: k = 3, n = 7                                    │
│                                                          │
│ Pick 1 → Pick 2 → Pick 4                                 │
│ temp = [1,2,4], k = 0, n = 0                             │
│                                                          │
│ Valid answer = [1,2,4]                                   │
├──────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                              │
│ Time:  O(2^9), excluding output copying.                 │
│ Space: O(9) recursion stack + temporary combination.     │
├──────────────────────────────────────────────────────────┤
│ KEY INTUITION:                                           │
│ Choose a number → Update k and n → Recurse → Undo choice │
│ → Try the next number.                                   │
└──────────────────────────────────────────────────────────┘

*/
