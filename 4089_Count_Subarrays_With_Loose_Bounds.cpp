// Time:- O(n)
// Space:- O(1)
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        // Initialize the size of nums
        int n=nums.size();
        // Initialize answer with 0
        long long ans=0;
        // Denotes starting index of a vaild range
        int startIdx=0;
        // Traverse nums
        int i=0;
        while(i<n){
            // If the current element is not in the range
            if(!(minK<=nums[i]&&nums[i]<=maxK)){
                // Calculate the length of the range
                long long len=i-startIdx;
                // Add all the possible number of subarrays possible within this range
                ans+=(len*(len+1)/2);
                // Shift the startIdx
                startIdx=i+1;
            }
            // Increment i
            i++;
        }
        // Handling the tail case
        long long len=i-startIdx;
        ans+=(len*(len+1)/2);
        // Return the final answer
        return ans;
    }
};
