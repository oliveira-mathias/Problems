class Solution {
public:
    // Time: O(l log(l) + m log(m) + n)
    // Space: O(m + n + log(l))
    vector<int> countServers(int n, vector<vector<int>>& logs, const int x, vector<int>& queries) {
        int m = queries.size();

        // Sort logs by timestamp
        sort(logs.begin(), logs.end(), 
        [](const vector<int>& a, const vector<int>& b) -> bool {
            return a[1] < b[1];
        });

        // Sort the queries by starting time
        vector<int> index(m);
        iota(index.begin(), index.end(), 0);
        sort(index.begin(), index.end(), 
        [&queries](int a, int b) -> bool {
            return queries[a] < queries[b];
        });

        vector<int> freq(n);
        vector<int> ans(m);
        int currActive = 0;
        int left = 0; int right = 0;
        for(int i=0; i<queries.size(); ++i) {
            int qEnd = queries[index[i]];
            int qStart = qEnd - x;

            // Fit the current window
            while(right < logs.size() && logs[right][1] <= qEnd) {
                int rightServer = logs[right][0]-1;
                if(freq[rightServer] == 0) {
                    currActive++;
                }
                freq[rightServer]++;
                right++;
            }
            while(left < logs.size() && logs[left][1] < qStart) {
                int leftServer = logs[left][0]-1;
                freq[leftServer]--;
                if(freq[leftServer] == 0) {
                    currActive--;
                }
                left++;
            }
            ans[index[i]] = n - currActive;
        }
        return ans;
    }
};
