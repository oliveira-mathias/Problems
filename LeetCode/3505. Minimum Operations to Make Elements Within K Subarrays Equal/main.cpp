// This solution contains many examples of what you shouldn't do!
// But also has an interesting leason about memory allocation overhead.
// The time complexity of this solution is O(MAX_R + n*log(MAX_R) + n*k).
// This complexity should be enough to pass all the test cases in the time constraint.
// However, due to the overhead of allocating and initializing large memory arrays,
// the solution got a TLE veredict.
// This issue is overcome by using static arrays.
// By doing this, we only allocate memory once through all test cases execution.
// Altough, this is a hack to get the AC veredict, it is interesting to see the impact
// of memory allocation overhead in practice.

constexpr long long MIN_E = -1'000'001;
constexpr long long MAX_E = 1'000'001;
constexpr long long MAX_R = MAX_E-MIN_E;
int STV[4*MAX_R+1] = {};
long long WTV[4*MAX_R+1] = {};


class SegTree {
    const int n = MAX_R;

    void addRec(int node, int L, int R, int pos) {
        // Base case
        if(L == R) {
            STV[node]++;
            WTV[node] += L;
            return;
        }

        // Recursive case
        int m = L + (R-L)/2;
        int leftNode = (node << 1);
        int rightNode = (node << 1) + 1;
        if(pos <= m) {
            addRec(leftNode, L, m, pos);
        }
        else {
            addRec(rightNode, m+1, R, pos);
        }
        STV[node] = STV[leftNode] + STV[rightNode];
        WTV[node] = WTV[leftNode] + WTV[rightNode];
    }

    void subRec(int node, int L, int R, int pos) {
        // Base case
        if(L == R) {
            STV[node]--;
            WTV[node] -= L;
            return;
        }

        // Recursive case
        int m = L + (R-L)/2;
        int leftNode = (node << 1);
        int rightNode = (node << 1) + 1;
        if(pos <= m) {
            subRec(leftNode, L, m, pos);
        }
        else {
            subRec(rightNode, m+1, R, pos);
        }
        STV[node] = STV[leftNode] + STV[rightNode];
        WTV[node] = WTV[leftNode] + WTV[rightNode];
    }

    pair<int, long long> queryRec(int node, int L, int R, int i, int j) {
        // Base case
        // Fully contained
        if(i <= L && R <= j) {
            return {STV[node], WTV[node]};
        }
        // Doesn't intersect at all
        if(L > j  || R < i) {
            return {0, 0};
        }

        // Recursive case
        int m = L + (R-L)/2;
        int leftNode = (node << 1);
        int rightNode = leftNode + 1;
        auto [lCount, lWeight] = queryRec(leftNode, L, m, i, j);
        auto [rCount, rWeight] = queryRec(rightNode, m+1, R, i, j);
        return {lCount + rCount, lWeight + rWeight};
    }

    int getNthElementRec(int node, int L, int R, int pos) {
        // Base case
        if(L==R) {
            return L;
        }

        // Recursive case
        int leftNode = (node << 1);
        int rightNode = leftNode + 1;
        int m = L + (R-L)/2;
        int leftCount = STV[leftNode];
        if(pos <= leftCount) {
            return getNthElementRec(leftNode, L, m, pos);
        }
        else {
            return getNthElementRec(rightNode, m+1, R, pos-leftCount);
        }
    }

    public:
    SegTree() {}

    void add(int pos) {
        addRec(1, 0, n-1, pos);
    }

    void sub(int pos) {
        subRec(1, 0, n-1, pos);
    }

    pair<int, long long> query(int i, int j) {
        return queryRec(1, 0, n-1, i, j);
    }

    int getNthElement(int pos) {
        return getNthElementRec(1, 0, n-1, pos);
    }
};

class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        const long long INF = numeric_limits<long long>::max();

        // Initializing the SegTree
        SegTree T;
        const int medianIndex = x/2 + (x%2);
        vector<long long> subArrCost(n, INF);
        for(int i=0; i<n; ++i) {
            // Add current Element
            T.add(nums[i]-MIN_E);

            // Not enough Element
            if(i < x-1){
              continue;
            }
            // Too much elements
            if(i >= x) {
                T.sub(nums[i-x]-MIN_E);
            }

            long long median = T.getNthElement(medianIndex) + MIN_E;
            auto [lowerFreq, lowerWeightSum] = T.query(0, median-MIN_E);
            auto [upperFreq, upperWeightSum] = T.query(median-MIN_E+1, MAX_E-MIN_E);

            // Fixing indexing offsset
            lowerWeightSum += MIN_E*lowerFreq;
            upperWeightSum += MIN_E*upperFreq;

            subArrCost[i-x+1] = upperWeightSum + (lowerFreq-upperFreq)*median - lowerWeightSum;
        }
        // Cleaning state for next test case :)
        for(int i=n-x; i<n; ++i) {
            T.sub(nums[i]-MIN_E);
        }

        vector<vector<long long>> DP(n+1, vector<long long>(k+1));
        for(int j=k; j>0; --j) {
            DP[n][j] = INF;
        }
        for(int j=1; j<=k; ++j) {
            for(int i=n-1; i>=0; --i) {
                if(i > n-x) {
                    DP[i][j] = INF;
                }
                else {
                    long long ans = INF;
                    // Choice 1: Start a subarray
                    if(DP[i+x][j-1] < INF) {
                        ans = min(ans, DP[i+x][j-1] + subArrCost[i]);
                    }
                    // Choice 2: Ignore Element i
                    ans = min(ans, DP[i+1][j]);
                    DP[i][j] = ans;
                }
            }
        }
        return DP[0][k];
    }
};
