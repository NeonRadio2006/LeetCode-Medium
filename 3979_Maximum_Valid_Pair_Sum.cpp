// Time:- O(n)
// Space:- O(1)
// AC
class Solution {
public:
    int maxValidPairSum(vector<int>& nums, int k) {
        // Initialize size of nums
        int n=nums.size();
        // Denotes the maximum of the suffix ending at k positions ahead
        int suffixMax=nums[n-1];
        // Initialize the answer
        int ans=INT_MIN;
        // Travserse the array backwards
        for(int i=n-k-1;i>=0;i--){
            // Update the answer and the suffixMax
            ans=max(ans,nums[i]+suffixMax);
            if(i>0){
                suffixMax=max(suffixMax,nums[i+k-1]);
            }
        }
        // Return the final answer
        return ans;
    }
};
