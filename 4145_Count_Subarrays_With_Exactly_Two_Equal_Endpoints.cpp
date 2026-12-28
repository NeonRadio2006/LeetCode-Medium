// Time:- O(n)
// Space:- O(n)
class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        // Keep a running freq map
        unordered_map<int,int>freq;
        // Initialize answer with 0
        int ans=0;
        // For every element in nums
        for(int x:nums){
            // Increment it's frequency
            freq[x]++;
            // If the frequency is at least 2 then a valid subarray can be formed
            if(freq[x]>=2){
                // So increment the answer
                ans++;
            }
        }
        // Return the final answer
        return ans;
    }
};
