
class Solution {// Time:  O(log(2 * 10^9))                      Space: O(1) 
public:
    typedef long long ll;

    // Store LCM values to avoid recalculating them
    ll ab, bc, ac, abc;

    // Count numbers from 1 to n that are divisible
    // by at least one of a, b, or c.
    ll countUglyNumbers(ll n, ll a, ll b, ll c)
    {
        // Count numbers divisible by a, b, and c individually.
        ll count = n/a + n/b + n/c;

        // Subtract numbers counted twice because they
        // are divisible by two numbers simultaneously.
        count -= n/ab;
        count -= n/bc;
        count -= n/ac;

        // Add back numbers divisible by all three.
        // They were counted 3 times, subtracted 3 times,
        // and therefore need to be added once.
        count += n/abc;

        return count;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        // Calculate LCM of every pair.
        // These are used in the Inclusion-Exclusion formula.
        ab = lcm(1LL * a, 1LL * b);
        bc = lcm(1LL * b, 1LL * c);
        ac = lcm(1LL * a, 1LL * c);

        // Calculate LCM of all three numbers.
        abc = lcm(1LL * ab, 1LL * c);

        // Apply Binary Search on Answer.
        // The nth ugly number lies between 1 and 2 * 10^9.
        ll low = 1;
        ll high = 2e9;

        // Store the smallest valid answer.
        ll ans = 2e9;

        while(low <= high)
        {
            // Find the middle value.
            ll mid = low + (high - low)/2;

            // Count how many ugly numbers exist
            // between 1 and mid.
            if(countUglyNumbers(mid, a, b, c) >= n)
            {
                // We have at least n ugly numbers.
                // So, mid can be a possible answer.
                ans = mid;

                // Search for a smaller valid answer.
                high = mid - 1;
            }
            else
            {
                // We have fewer than n ugly numbers.
                // So, search in the right half.
                low = mid + 1;
            }
        }

        // Return the smallest number containing
        // at least n ugly numbers up to it.
        return ans;
    }
};

/*

┌──────────────────────────────────────────────┐
│ Ugly Number III – LC 1201                    │
├──────────────────────────────────────────────┤
│ Approach: Binary Search + Inclusion-Exclusion│
│                                              │
│ Key Idea:                                    │
│ Find the smallest number having at least N   │
│ numbers divisible by a, b, or c.             │
│                                              │
│ 1. Calculate pairwise LCMs: ab, bc, ac.      │
│ 2. Calculate LCM(a, b, c).                   │
│ 3. Count using Inclusion-Exclusion Principle.│
│ 4. Apply Binary Search on Answer.            │
│ 5. If count >= n, store answer and go left.  │
│ 6. Otherwise, search right.                  │
│                                              │
│ Time:  O(log(2 * 10^9))                      │
│ Space: O(1)                                  │
└──────────────────────────────────────────────┘

*/
