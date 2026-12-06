class Solution {
public:
    // Time: O(n + group + beforeItems)
    // Space: O(n + group + beforeItems)
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // We treat each element outside of a group as a group of a single element
        for(int i=0; i<n; ++i) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        // Create the gruoups dag
        vector<vector<int>> groupsAdj(m);
        vector<vector<int>> componentsAdj(n);
        for(int i=0; i<beforeItems.size(); ++i) {
            for(int prior : beforeItems[i]) {
                // We are pushing repeated edges but this should not be a problem
                // For the topological sort algorithm
                if(group[i] != group[prior]) {
                    groupsAdj[group[i]].push_back(group[prior]);
                }
                else {
                    componentsAdj[i].push_back(prior);
                }
            }
        }

        enum class VisitedState {
            UNVISITED,
            ON_STACK,
            VISITED
        };
        auto appendTopoSort = [](this auto&& appendTopoSort, const vector<vector<int>>& adj, vector<VisitedState>& state, int node, vector<int>& topoSort) -> bool {
            if(state[node] == VisitedState::ON_STACK) return false;
            if(state[node] == VisitedState::VISITED) return true;

            state[node] = VisitedState::ON_STACK;
            for(int neigh : adj[node]) {
                if(!appendTopoSort(adj, state, neigh, topoSort)) {
                    return false;
                }
            }
            state[node] = VisitedState::VISITED;
            topoSort.push_back(node);
            return true;
        };

        // Construct the topo sort at group level
        vector<VisitedState> state(max(m, n), VisitedState::UNVISITED);
        vector<int> groupsTopoSort;
        groupsTopoSort.reserve(m);
        for(int node=0; node<m; ++node) {
            if(state[node] == VisitedState::UNVISITED) {
                if(!appendTopoSort(groupsAdj, state, node, groupsTopoSort)) {
                    return {};
                }
            }
        }

        vector<vector<int>> groups (m);
        for(int i=0; i<n; ++i) {
            groups[group[i]].push_back(i);
        }
        fill(state.begin(), state.end(), VisitedState::UNVISITED);
        vector<int> nodesTopoSort;
        nodesTopoSort.reserve(n);
        // Construct the topo sort at node level
        for(int group : groupsTopoSort) {
            for(int node : groups[group]) {
                if(state[node] == VisitedState::UNVISITED) {
                    if(!appendTopoSort(componentsAdj, state, node, nodesTopoSort)) {
                        return {};
                    }
                }
            }
        }
        return nodesTopoSort;
    }
};
