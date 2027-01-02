// 1.Recursive Approach
// Time:- O(2ⁿ)
// Space:- O(n)
// TLE
class Solution {
public:
    long long find(int i, int c, vector<int>& nums, string& s) {
        int n=nums.size();
        // Base case: finalize the last index (n - 1)
        if(i==n){
            return c?nums[n-1]:0;
        }
        // Option 1: Don't move (or no token at i)
        // Collect nums[i - 1] only if index i - 1 was already covered
        long long dontMove=(c?nums[i-1]:0)+find(i+1,s[i]=='1',nums,s);
        if(s[i]=='1'){
            // Option 2: Move token from i to i - 1
            // Index i - 1 is guaranteed to be covered; index i becomes empty (0)
            long long move=nums[i-1]+find(i+1,0,nums,s);
            return max(dontMove,move);
        }
        return dontMove;
    }
    long long maxTotal(vector<int>& nums, string s) {
        return find(1,s[0]=='1',nums,s);
    }
};
// 2.Memoized
// Time:- O(n)
// Space:- O(n)
// AC
class Solution {
public:
    long long find(int i,int c,vector<int>&nums,string&s,vector<vector<long long>>&dp) {
        int n=nums.size();
        // Base case: finalize the last index (n - 1)
        if(i==n){
            return c?nums[n-1]:0;
        }
        // If this state is already computed then return immediately
        if(dp[i][c]!=-1){
            return dp[i][c];
        }
        // Option 1: Don't move (or no token at i)
        // Collect nums[i - 1] only if index i - 1 was already covered
        long long dontMove=(c?nums[i-1]:0)+find(i+1,s[i]=='1',nums,s,dp);
        if(s[i]=='1'){
            // Option 2: Move token from i to i - 1
            // Index i - 1 is guaranteed to be covered; index i becomes empty (0)
            long long move=nums[i-1]+find(i+1,0,nums,s,dp);
            return dp[i][c]=max(dontMove,move);
        }
        // Return and store  the answer
        return dp[i][c]=dontMove;
    }
    long long maxTotal(vector<int>& nums, string s) {
        int n=nums.size();
        vector<vector<long long>>dp(n+1,vector<long long>(2,-1));
        return find(1,s[0]=='1',nums,s,dp);
    }
};
// 3.Tabulated
// Time:- O(n)
// Space:- O(n)
// AC
class Solution {
public:
    long long maxTotal(vector<int>& nums, string s) {
        int n=nums.size();
        vector<vector<long long>>dp(n+1,vector<long long>(2,0));
        dp[n][1]=nums[n-1];
        for(int i=n-1;i>=1;i--){
            for(int c=0;c<=1;c++){
                // Option 1: Don't move (or no token at i)
                // Collect nums[i - 1] only if index i - 1 was already covered
                long long dontMove=(c?nums[i-1]:0)+dp[i+1][s[i]=='1'];
                if(s[i]=='1'){
                    // Option 2: Move token from i to i - 1
                    // Index i - 1 is guaranteed to be covered; index i becomes empty (0)
                    long long move=nums[i-1]+dp[i+1][0];
                    dp[i][c]=max(dontMove,move);
                }
                else{
                    dp[i][c]=dontMove;
                } 
            }
        }
        return dp[1][s[0]=='1'];
    }
};
// 4.Space Optimized
// Time:- O(n)
// Space:- O(1)
// AC
class Solution {
public:
    long long maxTotal(vector<int>& nums, string s) {
        int n=nums.size();
        vector<vector<long long>>dp(n+1,vector<long long>(2,0));
        dp[n][1]=nums[n-1];
        long long next[2]={0,nums[n-1]};
        for(int i=n-1;i>=1;i--){
            long long curr[2]={0,0};
            for(int c=0;c<=1;c++){
                // Option 1: Don't move (or no token at i)
                // Collect nums[i - 1] only if index i - 1 was already covered
                long long dontMove=(c?nums[i-1]:0)+next[s[i]=='1'];
                if(s[i]=='1'){
                    // Option 2: Move token from i to i - 1
                    // Index i - 1 is guaranteed to be covered; index i becomes empty (0)
                    long long move=nums[i-1]+next[0];
                    curr[c]=max(dontMove,move);
                }
                else{
                    curr[c]=dontMove;
                } 
            }
            next[0]=curr[0];
            next[1]=curr[1];
        }
        return next[s[0]=='1'];
    }
};
// Greedy 
// Time:- O(n)  
// Space:- O(1)
class Solution {
public:
    long long maxTotal(vector<int>& nums, string s) {
        int n=nums.size();
        long long ans=0;
        int i=0;
        // Phase 1: Handle leading '1's starting from index 0
        // Since there is no '0' to their left and index 0 cannot move left,
        // all leading tokens stay at their original positions and cover their indices.
        while(i<n&&s[i]=='1'){
            ans+=nums[i];
            i++;
        }
        // Phase 2: Process every '0' together with the contiguous block of '1's after it
        // Pattern of each block: [ '0', '1', '1', ..., '1' ]
        // Suppose there are k tokens ('1's) in this block. Including the leading '0',
        // there are (k + 1) total positions.
        // Because each token can shift left by at most 1 step, we can leave ANY ONE position in this (k + 1)-length block uncovered and cover the other k positions:
        //   - Shift all tokens to the left of the chosen gap by 1 step left.
        //   - Leave all tokens to the right of the chosen gap in place.
        // To maximize the sum, we leave the minimum-value index uncovered.
        while(i<n){
            // Current index i is guaranteed to be '0' (the start of a new block)
            int minVal=nums[i];
            long long blockSum=nums[i];
            i++;
            // Extend the block across all immediately following '1's
            while(i<n&&s[i]=='1'){
                blockSum+=nums[i];
                minVal=min(minVal,nums[i]);
                i++;
            }
            // Add the sum of the entire block minus its single smallest element.
            // Edge case: if there were no '1's after this '0' (consecutive '0's),
            // blockSum == minVal == nums[start], so (blockSum - minVal) cleanly adds 0.
            ans+=blockSum-minVal;
        }
        // Return the final answer
        return ans;
    }
};
