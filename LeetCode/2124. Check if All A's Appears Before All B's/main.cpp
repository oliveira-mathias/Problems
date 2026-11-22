class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    bool checkString(const string& s) {
        char currBound = 'a';
        for(char c : s) {
            if(c < currBound) return false;
            currBound = max(currBound, c);
        }
        return true;
    }
};
