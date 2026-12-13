class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    bool canMakeSubsequence(const string& s, const string& t) {
        int n = t.size();
        int m = s.size();

        int DP_I_0 = m;
        int DP_I_1 = m;

        for(int i=n-1; i>=0; --i) {
            int DP_I_MINUS_1_0 = DP_I_0;
            int nextCharToMatch_0 = DP_I_0-1;
            // Here we matched the entire substring
            if(nextCharToMatch_0 < 0) return true;
            if(t[i]==s[nextCharToMatch_0]) {
                DP_I_MINUS_1_0--;
            }

            int option1 = DP_I_0-1;
            int option2 = DP_I_1;
            int nextCharToMatch_1 = DP_I_1-1;
            // Here we matched the entire substring
            if(nextCharToMatch_1 < 0) return true;
            if(t[i]==s[nextCharToMatch_1]) {
                option2--;
            }
            int DP_I_MINUS_1_1 = min(option1, option2);
            DP_I_0 = DP_I_MINUS_1_0;
            DP_I_1 = DP_I_MINUS_1_1;
        }
        return (DP_I_0 == 0) || (DP_I_1 == 0); 
    }
};
