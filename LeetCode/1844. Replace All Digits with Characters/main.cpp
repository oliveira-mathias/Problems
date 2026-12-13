class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    string replaceDigits(const string& s) {
        int n = s.size();
        string ans;
        ans.reserve(n);
        for(int i=0; i<n; i+=2) {
            char target = s[i];
            ans += target;
            if(i<n-1) {
                // shift(s[i], s[i+1])
                char offset = s[i+1]-'0';
                ans += (target + offset);
            }
        }
        return ans;
    }
};
