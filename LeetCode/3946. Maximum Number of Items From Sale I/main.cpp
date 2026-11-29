class Solution {
public:
    // Time: O(n² + n*budget)
    // Space: O(budget)
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Now we compute the DP
        vector<int> currRow(budget + 1), nextRow(budget + 1);
        for(int i=n-1; i>=0; --i) {
            // Compute the number of multiples
            int divides_i = 0;
            int factor_i = items[i][0];
            for(int j=0; j<n; ++j) {
                int factor_j = items[j][0];
                if(factor_j%factor_i==0) divides_i++;
            }
            // Remove the item i itself
            divides_i--;
            int price_i = items[i][1];
            // Compute DP[i][v]
            for(int v=0; v<=budget; ++v) {
                int option1 = 0;
                int option2 = 0;
                if (v-price_i >= 0) {
                    option1 = divides_i + 1 + nextRow[v-price_i];
                    option2 = 1 + currRow[v-price_i];
                }
                int option3 = nextRow[v];
                currRow[v] = max(option1, max(option2, option3));
            }

            // Swaping the rows
            swap(currRow, nextRow);
        }

        return nextRow[budget];
    }
};
