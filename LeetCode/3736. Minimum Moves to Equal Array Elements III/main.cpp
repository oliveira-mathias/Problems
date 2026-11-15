class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    int minMoves(vector<int>& nums) {
        int n = nums.size();
        int maxElement = nums[0];
        int sum = 0;
        for(int num : nums) {
            sum += num;
            maxElement = max(maxElement, num);
        }
        return n*maxElement - sum;
    }
};
