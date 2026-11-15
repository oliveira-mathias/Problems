class Solution {
public:
    // Time: O(n log(n) + m log(n))
    // Space: O(n + m)
    vector<int> assignTasks(const vector<int>& servers, const vector<int>& tasks) {
        int n = servers.size();
        int m = tasks.size();
        
        typedef pair<int, int> PII;
        priority_queue<PII, vector<PII>, greater<PII>> freeServers;
        typedef pair<long long, int> PLLI;
        priority_queue<PLLI, vector<PLLI>, greater<PLLI>> busyServers;

        queue<int> pendingTasks;
        // Initializing the servers
        for(int i=0; i<n; ++i) {
            freeServers.push({servers[i], i});
        }
        long long time = -1;
        vector<int> ans(m);
        while(time < m || !pendingTasks.empty()) {
            // Updating the time
            if(time < m) {
                time++;
            }
            else {
                // Skip times in which nothing happens
                time = busyServers.top().first;
            }

            // Update the queue
            if(time < m) {
                pendingTasks.push(time);
            }

            // Checking if any server has been released
            while(!busyServers.empty() && busyServers.top().first <= time) {
                auto [_, id] = busyServers.top();
                freeServers.push({servers[id], id});
                busyServers.pop();
            }

            // Assigning tasks to servers
            while(!freeServers.empty() && !pendingTasks.empty()) {
                auto [_, id] = freeServers.top();
                freeServers.pop();
                int task = pendingTasks.front();
                pendingTasks.pop();

                ans[task] = id;
                busyServers.push({time + tasks[task], id});
            }
        }
        return ans;
    }
};
