class Solution {
public:
    // Time: O(n)
    // Space: O(n)
    int longestConsecutive(const vector<int>& nums) {
        typedef pair<bool, bool> PBB;
        // For each node we store (hasPrevious, hasNext)
        unordered_map<int, PBB> nodes;

        // Create the chains
        for(int num : nums) {
            // Skip repeated elemments
            if(nodes.contains(num)) continue;

            // Create the node
            bool hasPrev = false;
            bool hasNext = false;
            // Stich the new node in the current chains
            if(nodes.contains(num-1)) {
                hasPrev = true;
                nodes[num-1].second = true;
            }
            if(nodes.contains(num+1)) {
                hasNext = true;
                nodes[num+1].first = true;
            }
            nodes[num] = {hasPrev, hasNext};
        }

        // Now we start the search
        int maxAns = 0;
        for(int num : nums) {
            // Only do the searchs at the heads
            if(!nodes[num].first) {
                // We search each chain at most once
                nodes[num].first = true;
                
                int currAns = 1;
                while(nodes[num].second) {
                    currAns++;
                    num++;
                }
                maxAns = max(currAns, maxAns);
            }
        }
        return maxAns;
    }
};
