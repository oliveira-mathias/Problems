class Solution {
public:
    // Time: O((n + m) log(m))
    // Space: O(log(m))
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        // Sort the arrays
        sort(arr2.begin(), arr2.end());

        int ans = 0;
        for(int x : arr1) {
            auto itLow = lower_bound(arr2.begin(), arr2.end(), x-d);
            auto itUp = upper_bound(arr2.begin(), arr2.end(), x);

            bool goodFromBelow = (itLow == arr2.end() || abs(x - *itLow) > d);
            bool goodFromAbove = (itUp == arr2.end() || abs(x - *itUp) > d);
            if(goodFromBelow && goodFromAbove) ans++;
        }
        return ans;
    }
};
