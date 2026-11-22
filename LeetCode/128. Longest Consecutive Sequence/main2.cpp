class Solution {
public:
    // Time: O(n)
    // Space: O(n)
    int longestConsecutive(const vector<int>& nums) {
        unordered_set<int> nodes;

        // Create the chains
        for(int num : nums) {
            nodes.insert(num);
        }

        // Now we start the search
        int maxAns = 0;
        for(int num : nodes) {
            // Only do the searchs at the heads
            if(!nodes.contains(num-1)) {
                int currAns = 0;
                while(nodes.contains(num)) {
                    currAns++;
                    num++;
                }
                maxAns = max(currAns, maxAns);
            }
        }
        return maxAns;
    }
};
