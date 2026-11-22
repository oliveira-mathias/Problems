class Solution {
public:
    // Time: O(n)
    // Space: O(n)
    vector<int> findSubtreeSizes(const vector<int>& parent, const string& s) {
        int n = s.size();
        // Build the adjacency list of the tree
        vector<vector<int>> adj(n, vector<int>());
        // Build the adjacencies
        for(int i=1; i<n; ++i) {
            int parentNode = parent[i];
            adj[parentNode].push_back(i);
        }

        // Build the new tree
        constexpr int ALPHA_SIZE = 26;
        vector<int> lastSeen(ALPHA_SIZE, -1);
        vector<int> subTreeSize(n, 1);
        const auto DFS = [&adj, &subTreeSize, &lastSeen, &s](this auto&& DFS, int parent, int node) -> void {
            // Compute the new parent of this node
            int charIndex = s[node]-'a';
            int newParent = parent;
            if(lastSeen[charIndex] != -1) {
                newParent = lastSeen[charIndex];
            }
            // Push the context
            int currLastSeen = lastSeen[charIndex];
            lastSeen[charIndex] = node;

            // Compute the subtree size
            for(int child : adj[node]) {
                DFS(node, child);
            }

            // Updating the parent subTreeSize
            if(newParent != -1) {
                subTreeSize[newParent] += subTreeSize[node];
            }

            // Pop the context
            lastSeen[charIndex] = currLastSeen;
        };
        DFS(-1, 0);

        return subTreeSize;
    }
};
