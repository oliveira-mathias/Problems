class Solution {
public:
    // Time: O(n²)
    // Space: O(1)
    int minimumSumSubarray(const vector<int>& nums, int l, int r) {
        int minimumPositiveSum = numeric_limits<int>::max();
        for(int w=l; w<=r; ++w) {
            int currSum = 0;
            // Compute the fisrt window sum
            for(int i=0; i<w; ++i) currSum += nums[i];
            if(currSum > 0) minimumPositiveSum = min(minimumPositiveSum, currSum);

            // Computing the other windows
            for(int i=w; i<nums.size(); ++i) {
                // Add currElement
                currSum += nums[i];
                // Remove first element of the window
                currSum -= nums[i-w];
                if(currSum > 0) minimumPositiveSum = min(minimumPositiveSum, currSum);
            }
        }
        return (minimumPositiveSum==numeric_limits<int>::max()) ? -1 : minimumPositiveSum;
    }
};
