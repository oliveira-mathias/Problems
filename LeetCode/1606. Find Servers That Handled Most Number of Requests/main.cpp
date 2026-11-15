class Solution {
public:
    // Time: O((m + k) log(k))
    // Space: O(k)
    vector<int> busiestServers(int k, const vector<int>& arrival, const vector<int>& load) {
        int m = arrival.size();

        // Initialize the servers
        vector<int> tasks(k);
        set<int> freeServers;
        for(int i=0; i<k; ++i) freeServers.insert(i);

        typedef pair<long long, int> PLLI;
        priority_queue<PLLI, vector<PLLI>, greater<PLLI>> busyServers;
        long long time = 0;
        int j = 0;
        while(j < m) {
            time = arrival[j];

            // Releasing done servers
            while(!busyServers.empty() && busyServers.top().first <= time) {
                auto [_, id] = busyServers.top();
                busyServers.pop();
                freeServers.insert(id);
            }

            // Assigning tasks to servers
            while(j < m && arrival[j] <= time) {
                // We search for the appropriate server
                int startIndex = j%k;
                int toComputeIndex = -1;
                auto it = freeServers.lower_bound(startIndex);
                if(it != freeServers.end()) {
                    toComputeIndex = *it;
                    freeServers.erase(it);
                }
                else if(!freeServers.empty()) {
                    auto it = freeServers.begin();
                    toComputeIndex = *it;
                    freeServers.erase(it);
                }
                // Assign task to server
                if(toComputeIndex >= 0) {
                    busyServers.push({time + load[j], toComputeIndex});
                    tasks[toComputeIndex]++;
                }
                // Move to next task
                ++j;
            }
        }

        // Computing the busiest servers
        int maxTask = 0;
        vector<int> ans;
        ans.reserve(k);
        for(int i=0; i<k; ++i) {
            if(tasks[i] > maxTask) {
                maxTask = tasks[i];
                ans.clear();
                ans.push_back(i);
            }
            else if(tasks[i] == maxTask) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};
