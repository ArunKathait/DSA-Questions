**********************************************APPROACH 1st(STACK)*********************************************************

class Solution {// TIME:  O(n)                              SPACE: O(n)
public:
    int calculate(string s) {

        // Length of the expression
        int n = s.length();

        // Stack stores numbers and intermediate results
        stack<int> st;

        // Stores the current number (supports multiple digits)
        int number = 0;

        // Stores the previous operator
        // Initially '+', because the first number is positive
        char op = '+';

        // Traverse the expression from left to right
        for (int i = 0; i < n; i++) 
        {
            // If current character is a digit,
            // build the number digit by digit
            if (isdigit(s[i])) 
            {
                number = number * 10 + (s[i] - '0');
            }

            // Process the number when:
            // 1. We encounter an operator (+, -, *, /).
            // 2. We reach the last character of the string.
            //
            // i == n - 1 is needed because the last number
            // does not have an operator after it.
            if ((!isdigit(s[i]) && s[i] != ' ') || i == n - 1) 
            {
                // Perform the operation using the PREVIOUS operator.

                if (op == '+') 
                {
                    // Addition:
                    // Push the current number as positive.
                    st.push(+number);
                }
                else if (op == '-') 
                {
                    // Subtraction:
                    // Push the current number as negative.
                    // Example: 3 - 2 becomes 3 + (-2).
                    st.push(-number);
                }
                else if (op == '*') 
                {

                    // Multiplication:
                    // Get the previous number from the stack.
                    int top = st.top();

                    // Remove the previous number.
                    st.pop();

                    // Multiply previous number with current number.
                    int newVal = top * number;

                    // Push the multiplication result back.
                    st.push(newVal);
                }
                else if (op == '/') 
                {

                    // Division:
                    // Get the previous number from the stack.
                    int top = st.top();

                    // Remove the previous number.
                    st.pop();

                    // Divide previous number by current number.
                    int newVal = top / number;

                    // Push the division result back.
                    st.push(newVal);
                }

                // Current operator becomes the previous operator
                // for processing the next number.
                op = s[i];

                // Reset number to build the next number.
                number = 0;
            }
        }

        // Add all the elements present in the stack.
        // Addition and subtraction are handled using
        // positive and negative numbers.
        // Multiplication and division are already calculated.
        int ans = 0;

        while (!st.empty()) 
        {
            // Add the top element to the answer.
            ans += st.top();

            // Remove the processed element.
            st.pop();
        }

        // Return the final evaluated expression.
        return ans;
    }
};

/*

┌────────────────────────────────────────────────┐
│        LEETCODE 227: BASIC CALCULATOR II       │
├────────────────────────────────────────────────┤
│ APPROACH: Stack (Single Pass)                  │
│                                                │
│ INTUITION:                                     │
│ Traverse expression left to right.             │
│ Process current number using PREVIOUS operator.│
│                                                │
├────────────────────────────────────────────────┤
│ VARIABLES:                                     │
│                                                │
│ number → Builds current number digit by digit. │
│ op     → Stores the previous operator.         │
│ st     → Stores numbers and intermediate       │
│          multiplication/division results.      │
│ ans    → Stores final sum of stack elements.   │
├────────────────────────────────────────────────┤
│ OPERATOR HANDLING:                             │
│                                                │
│ '+' → Push +number into stack.                 │
│       Example: 3 + 2 → [3, 2]                  │
│                                                │
│ '-' → Push -number into stack.                 │
│       Example: 3 - 2 → [3, -2]                 │
│                                                │
│ '*' → Pop stack top, multiply with number,     │
│       then push the result back.               │
│       Example: 3 + 2 * 2 → [3, 4]              │
│                                                │
│ '/' → Pop stack top, divide by number,         │
│       then push the result back.               │
│       Example: 8 / 2 → [4]                     │
├────────────────────────────────────────────────┤
│ IMPORTANT STEPS:                               │
│                                                │
│ 1. Build number using:                         │
│    number = number * 10 + digit                │
│                                                │
│ 2. Process when an operator is encountered.    │
│                                                │
│ 3. i == n-1 handles the last number because    │
│    there is no operator after the last digit.  │
│                                                │
│ 4. Update op = s[i] for the next number.       │
│                                                │
│ 5. Reset number = 0.                           │
│                                                │
│ 6. Finally, add all stack elements.            │
├────────────────────────────────────────────────┤
│ DRY RUN: 3 + 2 * 2 - 4 / 2                     │
│                                                │
│ After + : [3, 2]                               │
│ After * : [3, 4]                               │
│ After - : [3, 4, -4]                           │
│ After / : [3, 4, -2]                           │
│                                                │
│ Final Answer = 3 + 4 - 2 = 5                   │
├────────────────────────────────────────────────┤
│ WHY DOES IT WORK?                              │
│                                                │
│ + and - are stored as positive/negative        │
│ numbers, while * and / are calculated          │
│ immediately. This maintains operator           │
│ precedence without evaluating the expression   │
│ multiple times.                                │
├────────────────────────────────────────────────┤
│ TIME COMPLEXITY:  O(n)                         │
│ SPACE COMPLEXITY: O(n)                         │
├────────────────────────────────────────────────┤
│ CORE IDEA:                                     │
│ Addition/Subtraction → Store                   │
│ Multiplication/Division → Calculate immediately│
└────────────────────────────────────────────────┘

*/

**************************************************APPROACH 2nd(OPTIMAL)***************************************************

class Solution {// TIME COMPLEXITY:  O(n)                       SPACE COMPLEXITY: O(1)
public:
    int calculate(string s) {
        int n = s.length();

        int prev = 0;     // Stores the current term.
                          // It may still be affected by * or /.

        int number = 0;   // Builds the current number (including multi-digit numbers).

        int ans = 0;      // Stores the sum of completed terms.

        char op = '+';    // Stores the PREVIOUS operator.
                          // Initially '+', because the first number is positive.

        for(int i = 0; i < n; i++)
        {
            // Step 1: Build the current number.
            // Example: if characters are '1', '2', '3',
            // number becomes 1 -> 12 -> 123.
            if(isdigit(s[i]))
            {
                number = number * 10 + (s[i] - '0');
            }

            // Step 2: Process the current number when:
            // 1. We encounter an operator (+, -, *, /), OR
            // 2. We reach the last character of the string.
            //
            // Spaces are ignored and do not trigger processing.
            if((!isdigit(s[i]) && s[i] != ' ') || i == n - 1)
            {
                // IMPORTANT:
                // We process 'number' using the PREVIOUS operator (op),
                // not the operator at the current index.

                if(op == '+')
                {
                    // Complete the previous term and add it to ans.
                    ans += prev;

                    // Start a new positive term.
                    prev = number;
                }
                else if(op == '-')
                {
                    // Complete the previous term and add it to ans.
                    ans += prev;

                    // Start a new negative term.
                    // This helps handle subtraction without a separate operation.
                    prev = -number;
                }
                else if(op == '*')
                {
                    // Multiplication has higher precedence than + and -.
                    // So multiply directly with prev instead of adding it to ans.
                    prev = prev * number;
                }
                else if(op == '/')
                {
                    // Division also has higher precedence than + and -.
                    // Divide prev directly by the current number.
                    // C++ integer division truncates toward zero.
                    prev = prev / number;
                }

                // Store the current operator for processing the NEXT number.
                op = s[i];

                // Reset number so we can build the next number.
                number = 0;
            }
        }

        // Add the final pending term to the sum.
        // It was not added to ans inside the loop because there was
        // no following + or - operator to complete it.
        return ans + prev;

    }
};

/*

┌──────────────────────────────────────────────────┐
│         LEETCODE 227: BASIC CALCULATOR II        │
├──────────────────────────────────────────────────┤
│ APPROACH: Single Pass (Without Stack)            │
│                                                  │
│ VARIABLES:                                       │
│ ans    → Stores the sum of completed terms.      │
│ prev   → Stores the current term, which may      │
│          still need multiplication or division.  │
│ number → Builds the current number digit by      │
│          digit (e.g. 123).                       │
│ op     → Stores the previous operator, used to   │
│          decide how to process the current       │
│          number.                                 │
├──────────────────────────────────────────────────┤
│ OPERATOR LOGIC:                                  │
│                                                  │
│ '+' → Add prev to ans and start a new positive   │
│       term: prev = number                        │
│                                                  │
│ '-' → Add prev to ans and start a new negative   │
│       term: prev = -number                       │
│                                                  │
│ '*' → Multiply number with prev directly.        │
│       Do not add prev to ans yet.                │
│                                                  │
│ '/' → Divide prev by number directly.            │
│       Do not add prev to ans yet.                │
├──────────────────────────────────────────────────┤
│ IMPORTANT LOGIC:                                 │
│                                                  │
│ • + and - have lower precedence than * and /.    │
│ • Therefore, + and - complete the previous term. │
│ • Multiplication and division update prev        │
│   before it is added to ans.                     │
│ • op always represents the operator BEFORE the   │
│   current number.                                │
│ • i == n-1 ensures the last number is processed. │
│ • Spaces are ignored.                            │
│                                                  │
│ EXAMPLE: 3 + 2 * 2                               │
│                                                  │
│ ans = 3, prev = 4                                │
│ Result = ans + prev = 3 + 4 = 7                  │
├──────────────────────────────────────────────────┤
│ FINAL ANSWER: ans + prev                         │
│                                                  │
│ TIME COMPLEXITY:  O(n) — One traversal           │
│ SPACE COMPLEXITY: O(1) — Constant extra space    │
└──────────────────────────────────────────────────┘

*/
