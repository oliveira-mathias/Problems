class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    int minimumAverageDifference(const vector<int>& nums) {
        int n = nums.size();
        long long suffixSum = 0;
        for(int num : nums) suffixSum += num;
        // Computing the averages
        long long prefixSum = 0;
        long long minAvg = numeric_limits<long long>::max();
        int minIndex = -1;
        for(int i=0; i<n; ++i) {
            // Move number to prefix
            prefixSum += nums[i];
            suffixSum -= nums[i];
            // Update current minimum
            int suffixDenominator = (i==n-1) ? 1 : (n-i-1);
            long long avgDiff = abs((prefixSum/(i+1)) - (suffixSum/suffixDenominator));
            if(avgDiff < minAvg) {
                minAvg = avgDiff;
                minIndex = i;
            }
        }
        return minIndex;
    }
};
