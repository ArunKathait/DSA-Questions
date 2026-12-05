************************************************APPROACH 1st(STACK)*******************************************************

class Solution {// Time Complexity: O(n)                Auxiliary Space: O(n)
public:
    string resultingString(string s) {
        int n = s.length();

        // Stack to maintain the remaining characters
        stack<char> st;

        // Traverse the input string from left to right
        for(int i = 0; i < n; i++)
        {
            // Check whether the stack is not empty and
            // the current character and stack top are consecutive
            if(!st.empty() && (abs(st.top() - s[i]) == 1 || abs(st.top() - s[i]) == 25))
            {
                // Remove the stack's top character.
                // The current character is also removed
                // because it forms a valid adjacent pair.
                st.pop();
            }
            else
            {
                // No valid adjacent pair found.
                // Add the current character to the stack.
                st.push(s[i]);
            }
        }

        // Store the remaining characters in the answer
        string ans;

        // Extract all characters from the stack
        while(!st.empty())
        {
            // Stack follows LIFO, so characters
            // are extracted in reverse order.
            ans.push_back(st.top());

            st.pop();
        }

        // Restore the original left-to-right order
        reverse(ans.begin(), ans.end());

        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Resulting String                    │
├──────────────────────────────────────────────┤
│ • Approach: Stack                            │
│                                              │
│ • Key Idea:                                  │
│   Traverse string from left to right.        │
│   Compare current char with stack top.       │
│   If absolute difference == 1 or 25,         │
│   pop stack top (remove both characters).    │
│   Otherwise, push current character.         │
│   1 handles consecutive alphabets.           │
│   25 handles circular pairs (az, za).        │
│                                              │
│ • Pattern: Stack + String Simulation         │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n)                │
│ • Auxiliary Space:       O(n)                │
└──────────────────────────────────────────────┘

*/

******************************************APPROACH 2nd(STRING AS STACK)*************************************************

class Solution {// Time Complexity: O(n)                                  Auxiliary Space: O(n)  
public:
    string resultingString(string s) {
        int n = s.length();

        // Using string as a stack to maintain remaining characters
        string st;

        // Traverse the input string from left to right
        for(int i = 0; i < n; i++)
        {
            // Store the current character
            char currentChar = s[i];

            // Check whether the stack is not empty and
            // the current character is consecutive to the stack's top
            // Difference == 1: Handles ab, ba, bc, cb, ..., yz, zy
            // Difference == 25: Handles circular pairs az and za
            if(!st.empty() && (abs(st.back() - currentChar) == 1 || abs(st.back() - currentChar) == 25))
            {
                // Remove the stack's top character.
                // The current character is also removed because
                // both characters form a valid adjacent pair.
                st.pop_back();
            }
            else
            {
                // No valid adjacent pair found.
                // Push the current character into the stack.
                st.push_back(currentChar);
            }
        }

        // The stack/string now contains the final resulting string
        return st;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Problem: Resulting String                    │
├──────────────────────────────────────────────┤
│ • Approach: String as Stack                  │
│                                              │
│ • Key Idea:                                  │
│   Use string to simulate stack operations.   │
│   back()      -> Access top element.         │
│   push_back() -> Push character.             │
│   pop_back()  -> Remove top character.       │
│                                              │
│   Traverse input string left to right.       │
│   If absolute difference between back()      │
│   and current char is 1 or 25, pop_back().   │
│   Otherwise, push_back(currentChar).         │
│                                              │
│ • Pattern: String + Stack Simulation         │
├──────────────────────────────────────────────┤
│ • Time Complexity:       O(n)                │
│ • Auxiliary Space:       O(n)                │
└──────────────────────────────────────────────┘ 

*/
