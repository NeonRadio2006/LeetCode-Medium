class Solution {
public:
    double minPrice(vector<int>& prices, vector<int>& discounts) {
        // Initialize the size of both the input arrays
        int n=prices.size();
        int m=discounts.size();
        // Sort both the input arrays in descending order
        sort(prices.rbegin(),prices.rend());
        sort(discounts.rbegin(),discounts.rend());
        // i is for prices and j is for discounts
        int i=0,j=0;
        // Initialize the answer
        double ans=0.0;
        // Traverse on both arrays
        while(j<m&&i<n){
            ans+=(double)(prices[i]*(100-discounts[j])/100.0);
            i++;
            j++;
        }
        // If some item are left with no discount then add them directly to the answer
        if(n>m){
            while(i<n){
                ans+=prices[i]*1.0;
                i++;
            }
        }
        // Return the final answer
        return ans;
    }
};
