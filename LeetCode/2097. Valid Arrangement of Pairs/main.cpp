class Solution {
public:
    // Time: O(n)
    // Space: O(n)
    vector<vector<int>> validArrangement(const vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDegree;

        // Creating the graph
        for(const vector<int>& p : pairs) {
            int s = p[0];
            int t = p[1];
            adj[s].push_back(t);
            inDegree[t]++;
        }

        // Searching fo the start node
        int startNode = pairs[0][0];
        for(const auto& p : adj) {
            int node = p.first;
            const vector<int>& neighs = p.second;
            int inDeg = inDegree[node];
            if(inDeg < neighs.size()) {
                startNode = node;
                break;
            }
        }

        // Computing the eulerian path
        vector<int> path;
        path.reserve(pairs.size() + 1);
        stack<int> st;
        st.push(startNode);
        while(!st.empty()) {
            int node = st.top();
            vector<int>& nodeAdj = adj[node];
            if(nodeAdj.empty()) {
                path.push_back(node);
                st.pop();
            }
            else {
                int neigh = nodeAdj.back();
                st.push(neigh);
                nodeAdj.pop_back();
            }
        }

        // Extracting the pairs
        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for(int i=path.size()-2; i>=0; --i) {
            ans.push_back({path[i+1], path[i]});
        }
        return ans;
    }
};
