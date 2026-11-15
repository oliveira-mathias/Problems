class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    int climbStairs(int n, const vector<int>& costs) {
        const int INF = numeric_limits<int>::max();
        int DP[4] = {INF, INF, INF, INF};
        const auto shiftVec = [](int vec[4]) -> void {
            vec[0] = vec[1];
            vec[1] = vec[2];
            vec[2] = vec[3];
        };

        // Base case
        DP[3] = 0;
        // Recursive case
        for(int i=1; i<=n; ++i) {
            shiftVec(DP);

            int option1 = DP[2] + 1;
            int option2 = (i-2 >= 0) ? (DP[1] + 4) : INF;
            int option3 = (i-3 >= 0) ? (DP[0] + 9) : INF;

            DP[3] = min({option1, option2, option3}) + costs[i-1];
        }
        return DP[3];
    }
};
