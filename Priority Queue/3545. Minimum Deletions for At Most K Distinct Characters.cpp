*************************************************APPROACH 1st************************************************************

class Solution {// TIME  : O(n + m log k)                         SPACE : O(m)
public:
    // P stores {frequency, character}
    typedef pair<int, int> P;

    int minDeletion(string s, int k) {

        // Step 1: Count the frequency of each character
        unordered_map<int, int> ump;

        for (auto &x : s) 
        {
            ump[x]++;
        }

        // Step 2: Create a Min Heap of pairs
        // First element = frequency
        // Second element = character
        //
        // Min Heap keeps the smallest frequency at the top.
        priority_queue<P, vector<P>, greater<P>> pq;

        // Step 3: Keep only the k characters
        // having the highest frequencies.
        for (auto &it : ump) 
        {
            // Insert {frequency, character} into heap
            pq.push({it.second, it.first});

            // If heap size exceeds k,
            // remove the character with the smallest frequency.
            if (pq.size() > k) 
            {
                pq.pop();
            }
        }

        // Step 4: Calculate the total frequency
        // of the characters that we are keeping.
        int kept = 0;

        while (!pq.empty()) 
        {
            // Get the frequency of the top character
            int freq = pq.top().first;

            // Add its frequency to the kept count
            kept += freq;

            pq.pop();
        }

        // Step 5: Delete all occurrences of characters
        // that were not retained.
        //
        // Total characters - Characters kept = Minimum deletions
        return s.length() - kept;
    }
};

/*

┌──────────────────────────────────────────────────┐
│       MINIMUM DELETIONS TO KEEP K DISTINCT       │
├──────────────────────────────────────────────────┤
│ Approach: Frequency Map + Min Heap               │
├──────────────────────────────────────────────────┤
│ STEP 1: Frequency Counting                       │
│  • Use unordered_map to count each character.    │
│  • Store {character, frequency}.                 │
│                                                  │
│ STEP 2: Min Heap                                 │
│  • Store {frequency, character} in Min Heap.     │
│  • Maintain heap size at most K.                 │
│  • If size > K, remove the smallest frequency.   │
│  • This ensures K highest frequencies remain.    │
│                                                  │
│ STEP 3: Calculate Kept Characters                │
│  • Sum frequencies remaining in the heap.        │
│  • These are the characters we don't delete.     │
│                                                  │
│ STEP 4: Calculate Minimum Deletions              │
│  • Total characters = s.length()                 │
│  • Kept characters = Sum of heap frequencies     │
│  • Answer = Total characters - Kept characters   │
├──────────────────────────────────────────────────┤
│ EXAMPLE                                          │
│ s = "aaabbc", k = 2                              │
│                                                  │
│ Frequency: a = 3, b = 2, c = 1                   │
│                                                  │
│ Min Heap (size 2):                               │
│ Insert 3 → {3}                                   │
│ Insert 2 → {2, 3}                                │
│ Insert 1 → {2, 3}  (Remove 1)                    │
│                                                  │
│ Kept frequencies = 3 + 2 = 5                     │
│ Total characters = 6                             │
│ Answer = 6 - 5 = 1                               │
├──────────────────────────────────────────────────┤
│ KEY OBSERVATION                                  │
│ • Delete characters with smaller frequencies.    │
│ • Keep the K most frequent distinct characters.  │
│ • Min Heap top always gives the smallest freq.   │
├──────────────────────────────────────────────────┤
│ TIME  : O(n + m log k)                           │
│ SPACE : O(m)                                     │
│                                                  │
│ n = String length                                │
│ m = Number of distinct characters                │
└──────────────────────────────────────────────────┘

*/

*********************************************APPROACH 2nd(OPTIMAL)******************************************************

class Solution {// Time  : O(n + 26 log 26) = O(n)             Space : O(26) = O(1)
public:
    int minDeletion(string s, int k) {

        // Length of the string
        int n = s.length();

        // Step 1: Create a frequency array for 26 lowercase letters.
        // freq[0] = frequency of 'a'
        // freq[1] = frequency of 'b'
        // ...
        // freq[25] = frequency of 'z'
        vector<int> freq(26, 0);

        // Step 2: Count the frequency of each character.
        for (auto &ch : s) {
            freq[ch - 'a']++;
        }

        // Step 3: Sort frequencies in ascending order.
        // Smaller frequencies come first.
        // Larger frequencies come last.
        sort(freq.begin(), freq.end());

        // Step 4: Delete all occurrences of characters
        // having the smallest frequencies.
        //
        // freq.begin()       -> Starting of the array
        // freq.end() - k     -> Last k elements are excluded
        //
        // Therefore, accumulate() adds the first (26-k)
        // frequencies, which represent the characters deleted.
        //
        // Return the total number of deletions.
        return accumulate(freq.begin(), freq.end() - k, 0);
    }
};

/*

┌──────────────────────────────────────────────────────┐
│        MINIMUM DELETIONS TO KEEP K DISTINCT          │
├──────────────────────────────────────────────────────┤
│ APPROACH: Frequency Array + Sorting                  │
├──────────────────────────────────────────────────────┤
│ STEP 1: Count Character Frequencies                  │
│  • Create freq[26] for lowercase English letters.    │
│  • Use freq[ch - 'a']++ to count occurrences.        │
│                                                      │
│ STEP 2: Sort Frequencies                             │
│  • Sort the frequency array in ascending order.      │
│  • Smaller frequencies appear at the beginning.      │
│  • Larger frequencies appear at the end.             │
│                                                      │
│ STEP 3: Decide Which Characters to Delete            │
│  • We can retain at most K distinct characters.      │
│  • Keep the K largest frequencies.                   │
│  • Delete all occurrences of the remaining chars.    │
│                                                      │
│ STEP 4: Calculate Minimum Deletions                  │
│  • freq.begin()       -> Starting of array.          │
│  • freq.end() - k     -> Excludes last K elements.   │
│  • accumulate()      -> Adds frequencies to delete.  │
│                                                      │
│  ANSWER:                                             │
│  accumulate(freq.begin(), freq.end() - k, 0)         │
├──────────────────────────────────────────────────────┤
│ DRY RUN                                              │
│ s = "aaabbc", k = 2                                  │
│                                                      │
│ Frequency: a=3, b=2, c=1                             │
│ Sorted:     [0, 0, ..., 1, 2, 3]                     │
│                                                      │
│ Keep:       3 + 2 = 5                                │
│ Delete:     1                                        │
│                                                      │
│ Minimum Deletions = 1                                │
├──────────────────────────────────────────────────────┤
│ KEY OBSERVATION                                      │
│  • Greedily remove least frequent characters.        │
│  • Retain the most frequent K distinct characters.   │
│  • Zero frequencies do not affect the answer.        │
├──────────────────────────────────────────────────────┤
│ COMPLEXITY                                           │
│  Time  : O(n + 26 log 26) = O(n)                     │
│  Space : O(26) = O(1)                                │
│                                                      │
│ INTERVIEW TIP:                                       │
│  Sorting helps avoid maintaining a Min Heap.         │
│  Fixed alphabet size makes sorting very efficient.   │
└──────────────────────────────────────────────────────┘

*/
