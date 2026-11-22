class Solution {
public:
    // Time: O(n)
    // Space: O(n)
    vector<int> findSubtreeSizes(const vector<int>& parent, const string& s) {
        int n = s.size();
        // Build the adjacency list of the tree
        vector<vector<int>> adj(n, vector<int>());
        const auto buildAdjacencyList = [n](vector<vector<int>>& adj, const vector<int>& parent) -> void {
            // Clean the list
            for(int i=0; i<n; ++i) adj[i].clear();
            // Build the adjacencies
            for(int i=1; i<n; ++i) {
                int parentNode = parent[i];
                adj[parentNode].push_back(i);
            }
        };
        buildAdjacencyList(adj, parent);

        // Build the new tree
        vector<int> newParent(n);
        constexpr int ALPHA_SIZE = 26;
        vector<int> lastSeen(ALPHA_SIZE, -1);
        const auto DFS = [&adj, &newParent, &lastSeen, &s](this auto&& DFS, int parent, int node) -> void {
            // We define the new parent of the node
            int nodeIndex = s[node] - 'a';
            int currentLastSeen = lastSeen[nodeIndex];
            if(lastSeen[nodeIndex] != -1) {
                newParent[node] = lastSeen[nodeIndex];
            }
            else {
                newParent[node] = parent;
            }

            // Continuing the search
            lastSeen[nodeIndex] = node;
            for(int child : adj[node]) {
                DFS(node, child);
            }

            // Pop the context off
            lastSeen[nodeIndex] = currentLastSeen;
        };
        DFS(-1, 0);

        // Build the adjacency list of the new tree
        buildAdjacencyList(adj, newParent);
        vector<int> subTreeSize(n);
        const auto compSize = [&adj, &subTreeSize](this auto&& compSize, int node) -> void {
            // Base case
            subTreeSize[node] = 1;

            // Recursive case
            for(int child : adj[node]) {
                compSize(child);
                subTreeSize[node] += subTreeSize[child];
            }
        };
        compSize(0);

        return subTreeSize;
    }
};
