class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    int numOfSubarrays(const vector<int>& arr) {
        constexpr int MOD = 1'000'000'007;
        long long ans = 0;
        int evenPrefix = 1;
        int oddPrefix = 0;
        unsigned currParity = 0;
        for(unsigned num : arr) {
            currParity ^= (num & 1U);

            // Check for the parity of the current sum
            if(currParity) {
                // odd - even = odd
                ans = ans + evenPrefix;
                oddPrefix++;
            }
            else {
                // even - odd = odd
                ans = ans + oddPrefix;
                evenPrefix++;
            }
        }
        return ans%MOD;
    }
};
