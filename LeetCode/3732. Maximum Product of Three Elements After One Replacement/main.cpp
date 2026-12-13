class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    long long maxProduct(const vector<int>& nums) {
        int maxModElem = 0;
        int secMaxModElem = 0;
        for(int num : nums) {
            int absNum = abs(num);
            if(absNum > maxModElem) {
                secMaxModElem = maxModElem;
                maxModElem = absNum;
            }
            else if(absNum > secMaxModElem) {
                secMaxModElem = absNum;
            }
        }
        constexpr long long updatedElemMod = 100'000;
        return (updatedElemMod*maxModElem)*secMaxModElem;
    }
};
