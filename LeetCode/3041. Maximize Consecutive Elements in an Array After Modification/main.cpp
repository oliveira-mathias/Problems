class Solution {
public:
    // Time: O(n log(n))
    // Space: O(log(n))
    int maxSelectedElements(vector<int>& nums) {
        // Sorting the array
        sort(nums.begin(), nums.end());

        int n = nums.size();

        int maxSeq = 1;

        // DP state
        int DP_i_plus_1_I = 1; // When we increase
        int DP_i_plus_1_N = 1; // When we don't increase

        // Recursive case
        for(int i=n-2; i>=0; --i) {
            // N case
            int DP_i_N = 0;
            if(nums[i]+1 == nums[i+1]) {
                DP_i_N = max(DP_i_N, DP_i_plus_1_N);
            }
            else if(nums[i]+1==nums[i+1]+1) {
                DP_i_N = max(DP_i_N, DP_i_plus_1_I);
            }
            DP_i_N++;
            // I case
            int DP_i_I = 0;
            if(nums[i]+2==nums[i+1]) {
                DP_i_I = max(DP_i_I, DP_i_plus_1_N);
            }
            else if(nums[i]+2 == nums[i+1]+1) {
                DP_i_I = max(DP_i_I, DP_i_plus_1_I);
            }
            DP_i_I++;

            // Handling repeated elements
            // In the case of [3,4,4,4,...] I can start the sequence at 3
            // using any of the repeated 4 in the array
            if(nums[i]==nums[i+1]) {
                DP_i_N = max(DP_i_N, DP_i_plus_1_N);
                DP_i_I = max(DP_i_I, DP_i_plus_1_I);
            }

            // State transistion
            DP_i_plus_1_N = DP_i_N;
            DP_i_plus_1_I = DP_i_I;

            // tracking max sequence
            maxSeq = max({maxSeq, DP_i_plus_1_N, DP_i_plus_1_I});
        }
        return maxSeq;
    }
};
