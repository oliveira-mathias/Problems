class Solution {
public:
    // Time: O(n)
    // Space: O(n) -- Including return value size
    string resultingString(const string& s) {
        constexpr int ALPHA_SIZE = 26;
        const auto isAdj = [](char a, char b) -> bool {
            const int aNext = ((a-'a'+1)%ALPHA_SIZE) + 'a';
            if(aNext == b) return true;
            const int bNext = ((b-'a'+1)%ALPHA_SIZE) + 'a';
            if(bNext==a) return true;
            return false;
        };
        string ans;
        ans.reserve(s.size());
        for(char c : s) {
            if(!ans.empty() && isAdj(ans.back(), c)) {
                ans.pop_back();
            }
            else {
                ans.push_back(c);
            }
        }
        return ans;
    }
};
