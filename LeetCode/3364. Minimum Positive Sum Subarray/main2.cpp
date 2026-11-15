class Solution {
public:
    // Time: O(n log(n))
    // Space: O(n)
    int minimumSumSubarray(const vector<int>& nums, int l, int r) {
        int n = nums.size();
        vector<int> prefix(n);
        // Compute the prefixes
        prefix[0] = nums[0];
        for(int i=1; i<nums.size(); ++i) {
            prefix[i] = prefix[i-1] + nums[i];
        }
        int minPosSum = numeric_limits<int>::max();
        multiset<int> feasibles;
        for(int i=l-1; i<nums.size(); ++i) {
            // Add the new feasible open prefix
            feasibles.insert(prefix[i-l+1]-nums[i-l+1]);

            // Remove unfeasible prefix
            if(i >= r) {
                auto it = feasibles.find(prefix[i-r]-nums[i-r]);
                feasibles.erase(it);
            }

            // Here the container is correct
            // Compute the query
            auto it = feasibles.lower_bound(prefix[i]);
            if(it != feasibles.begin()) {
                --it;
                minPosSum = min(minPosSum, prefix[i]-*it);
            }
        }
        return (minPosSum==numeric_limits<int>::max()) ? -1 : minPosSum;
    }
};
