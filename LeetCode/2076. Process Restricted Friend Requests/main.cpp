class DSU {
    vector<int> parent;
    vector<int> rank;
    int n;
    public:
    DSU(int _n) : n(_n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank = vector<int>(n);
    }

    int Find(int node) {
        if(parent[node]==node) {
            return node;
        }
        return parent[node] = Find(parent[node]);
    }

    void Union(int node1, int node2) {
        int parent1 = Find(node1);
        int parent2 = Find(node2);

        if(parent1 == parent2) return;
        if(rank[parent1] >= rank[parent2]) {
            parent[parent2] = parent1;
            if(rank[parent1]==rank[parent2]) {
                rank[parent1]++;
            }
        }
        else {
            parent[parent1] = parent2;
        }
    }
};

class Solution {
public:
    // Time: O(alpha(n)*restrictions*requests + n)
    // Space: O(n)
    vector<bool> friendRequests(int n, const vector<vector<int>>& restrictions, const vector<vector<int>>& requests) {
        int m = requests.size();
        vector<bool> result;
        result.reserve(m);
        DSU tree(n);

        for(const vector<int>& request : requests) {
            int u = request[0];
            int v = request[1];
            int parentU = tree.Find(u);
            int parentV = tree.Find(v);

            if(parentU == parentV) {
                result.push_back(true);
                continue;
            }

            bool canMerge = true;
            for(const vector<int>& restriction : restrictions) {
                int x = restriction[0];
                int y = restriction[1];
                int parentX = tree.Find(x);
                int parentY = tree.Find(y);
                // We check if (u~x and v~y) or (u~y and v~x)
                if(((parentU==parentX) && (parentV==parentY)) || ((parentU==parentY) && (parentV==parentX))) {
                    canMerge = false;
                    break;
                }
            }

            if(canMerge) {
                tree.Union(u, v);
            }
            result.push_back(canMerge);
        }
        return result;
    }
};
