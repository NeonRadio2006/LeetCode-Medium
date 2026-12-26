class Solution {
public:
    vector<vector<int>> findDisappearedNumbers(vector<int>& nums, int lower, int upper) {
        // Sort nums in ascending order
        sort(nums.begin(),nums.end());
        // Initialize an empty ans vector
        vector<vector<int>>ans;
        // next denotes current left boundary of the range that is to be inserted
        int next=lower;
        // Traverse nums
        for(int x:nums){
            // If x does no belong to this range then continue
            if(x<next){
                continue;
            }
            // If we have crossed upper then break 
            if(x>upper){
                break;
            }
            // If new contigous segment of missing elements is found then insert the range into the ans vector
            if(x>next){
                ans.push_back({next,x-1});
            }
            // Update next to new lwft boundary
            next=x+1;
        }
        // Edge case of gap left between last element and upper 
        if(next<=upper){
            ans.push_back({next,upper});
        }
        // Return the final answer
        return ans;
    }
};
