class Solution {
public:
    // Time: O(1)
    // Space: O(1)
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        if (need1 < need2) {
            swap(need1, need2);
            swap(cost1, cost2);
        }
        long long y1 = min(cost1, costBoth);
        long long y2 = min(static_cast<long long>(cost2), costBoth-y1);
        return need1*y1 + need2*y2;
    }
};
