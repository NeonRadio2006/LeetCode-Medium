class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        // Initialize the size of nums
        int n=nums.size();
        // Map to store all the indices of every distinct element
        unordered_map<int,vector<int>>indicesOf;
        // Store indices of every distinct element
        for(int i=0;i<n;i++){
            indicesOf[nums[i]].push_back(i);
        }
        // Initialize answer with 0
        int ans=0;
        // Traverse through map
        for(auto& it:indicesOf){
            // Get the indices for this element
            vector<int>indices=it.second;
            // If the number of occurences are lesser than 3 then ignore this
            if(indices.size()<3){
                continue;
            }
            // Get the difference between the first two elements
            int diff=indices[1]-indices[0];
            bool valid=true;
            // Start from the 3rd index
            for(int i=2;i<indices.size();i++){
                // If the diff does not matches then mark valid as false and break immediately
                if(indices[i]-indices[i-1]!=diff){
                    valid=false;
                    break;
                }
            }
            // If valid is still true then increment the answer
            if(valid){
                ans++;
            }
        }
        // Return the final answer
        return ans;
    }
};
