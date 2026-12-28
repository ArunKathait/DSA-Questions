***********************************************APPROACH 1st*************************************************************

class Solution {// Time:  O(n log n + n*m)                   Space: O(n*m)
public:
    vector<vector<int>> sortTheStudents(vector<vector<int>>& score, int k) {

        // n = total number of students (rows)
        // m = total number of subjects (columns)
        int n = score.size();
        int m = score[0].size();

        // Store each student's kth score along with their original row index.
        // first  = kth score of the student
        // second = original row index in the score matrix
        //
        // Example:
        // If score[0][k] = 90, store {90, 0}
        // If score[1][k] = 80, store {80, 1}
        vector<pair<int, int>> studentScores;

        for(int i = 0; i < n; i++)
        {
            // Store the kth score and the student's original index.
            // We need the index later to retrieve the complete student row.
            studentScores.push_back({score[i][k], i});
        }

        // Sort all pairs in descending order.
        // rbegin() and rend() sort in reverse order.
        // This arranges students according to their kth scores,
        // from highest score to lowest score.
        sort(studentScores.rbegin(), studentScores.rend());

        // Create the answer matrix to store students in sorted order.
        // It has n rows and m columns, just like the original matrix.
        vector<vector<int>> answer(n, vector<int>(m));

        // Tracks the row where the next sorted student will be placed.
        int sortedRow = 0;

        // Traverse the sorted pairs.
        // Each pair contains the kth score and original row index.
        for(auto &student : studentScores)
        {
            // Retrieve the original row index of the current student.
            // student.first  = kth score
            // student.second = original row index
            int originalIndex = student.second;

            // Copy all subjects' scores of this student
            // from the original matrix into the answer matrix.
            for(int j = 0; j < m; j++)
            {
                // Copy the jth subject score from the original row
                // into the current sorted row.
                answer[sortedRow][j] = score[originalIndex][j];
            }

            // Move to the next row in the answer matrix
            // for the next student.
            sortedRow++;
        }

        // Return the complete matrix sorted by the kth column
        // in descending order.
        return answer;
    }
};

/*

┌──────────────────────────────────────────────────────────────┐
│       2545. SORT THE STUDENTS BY THEIR KTH SCORE             │
├──────────────────────────────────────────────────────────────┤
│ APPROACH: SORT PAIRS + RECONSTRUCT MATRIX                    │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│ 1. STORE SCORE + ORIGINAL INDEX                              │
│    Store {score[i][k], i} in a pair vector.                  │
│                                                              │
│    Example:                                                  │
│    score = {{10,6,9}, {7,5,11}, {4,8,3}}, k = 2              │
│                                                              │
│    studentScores = {{9,0}, {11,1}, {3,2}}                    │
│                                                              │
│    first  = kth score                                        │
│    second = original row index                               │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│ 2. SORT PAIRS IN DESCENDING ORDER                            │
│    sort(studentScores.rbegin(), studentScores.rend());       │
│                                                              │
│    After sorting:                                            │
│    {{11,1}, {9,0}, {3,2}}                                    │
│                                                              │
│    Now students are ordered by kth score: 11 > 9 > 3.        │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│ 3. GET ORIGINAL ROW INDEX                                    │
│    originalIndex = student.second;                           │
│                                                              │
│    For {11,1}, originalIndex = 1.                            │
│    So, retrieve the original row: score[1].                  │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│ 4. COPY THE COMPLETE ROW                                     │
│    answer[sortedRow][j] = score[originalIndex][j];           │
│                                                              │
│    Copy every subject score, not just the kth score.         │
│    sortedRow++ moves to the next answer row.                 │
│                                                              │
│    FINAL ANSWER:                                             │
│    {{7,5,11},                                                │
│     {10,6,9},                                                │
│     {4,8,3}}                                                 │
│                                                              │
├──────────────────────────────────────────────────────────────┤
│ KEY IDEA:                                                    │
│ Sort by kth score, preserve original indices, and use those  │
│ indices to retrieve and copy complete student rows.          │
├──────────────────────────────────────────────────────────────┤
│ COMPLEXITY:                                                  │
│ Time:  O(n log n + n*m)                                      │
│ Space: O(n*m) answer + O(n) pair vector                      │
├──────────────────────────────────────────────────────────────┤
│ REMEMBER:                                                    │
│ STORE → SORT → GET INDEX → COPY COMPLETE ROW                 │
│                                                              │
│ pair.first  = kth score                                      │
│ pair.second = original row index                             │
└──────────────────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd**********************************************************

class Solution {// TIME:  O(n log n * m)                       SPACE: O(log n)
public:
    vector<vector<int>> sortTheStudents(vector<vector<int>>& score, int k) {

        // Create a lambda function to compare two student rows.
        // [k] captures the column index k from the outer function.
        //
        // a = first student's complete row
        // b = second student's complete row
        //
        // We compare their kth scores to decide their sorting order.

        auto lambda = [k](vector<int>& a, vector<int>& b)
        {
            // Return true if student 'a' has a higher kth score
            // than student 'b'.
            //
            // This sorts students in DESCENDING order.
            // Higher score comes before lower score.
            return a[k] > b[k];
        };

        // Sort the complete matrix using our lambda comparator.
        //
        // score.begin() = beginning of the matrix
        // score.end()   = end of the matrix
        // lambda        = comparison logic
        //
        // The entire student rows are rearranged,
        // not just the kth column.

        sort(score.begin(), score.end(), lambda);

        // Return the sorted matrix.
        return score;
    }
};

/*

┌──────────────────────────────────────────────────────┐
│       2545. SORT THE STUDENTS BY THEIR KTH SCORE     │
├──────────────────────────────────────────────────────┤
│ APPROACH: LAMBDA + CUSTOM COMPARATOR                 │
├──────────────────────────────────────────────────────┤
│                                                      │
│ 1. CREATE A LAMBDA                                   │
│    auto lambda = [k](vector<int>& a, vector<int>& b) │
│                                                      │
│    [k] captures the column index.                    │
│    a and b represent two complete student rows.      │
│                                                      │
│ 2. COMPARE KTH SCORES                                │
│    return a[k] > b[k];                               │
│                                                      │
│    Higher score comes first.                         │
│    '>' means descending order.                       │
│                                                      │
│ 3. APPLY THE COMPARATOR                              │
│    sort(score.begin(), score.end(), lambda);         │
│                                                      │
│    Sorts complete rows based on their kth score.     │
│    All other subject scores move with their row.     │
│                                                      │
│ 4. RETURN THE SORTED MATRIX                          │
│    return score;                                     │
│                                                      │
├──────────────────────────────────────────────────────┤
│ KEY IDEA:                                            │
│ Lambda decides HOW to compare two rows.              │
│ sort() rearranges the rows using that comparison.    │
├──────────────────────────────────────────────────────┤
│ TIME:  O(n log n * m)                                │
│ SPACE: O(log n) auxiliary sorting stack              │
├──────────────────────────────────────────────────────┤
│ REMEMBER:                                            │
│ a[k] > b[k]  → DESCENDING ORDER                      │
│ a[k] < b[k]  → ASCENDING ORDER                       │
└──────────────────────────────────────────────────────┘

*/
