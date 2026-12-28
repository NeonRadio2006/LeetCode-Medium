// 1.Pure Recursion
// Time:- O(3ⁿ)
// Space:- O(n)
// TLE
class Solution {
public:
    long long find(int idx,int prevState,int n,int oldK,vector<int>&decay,vector<vector<int>>&events,vector<vector<int>>&transitionCost){
        // Base Case
        if(idx>=n){
            return 0;
        }
        // Initialize answer for this state
        long long ans=LLONG_MIN;
        // Try every possibility of jump
        for(int j=0;j<3;j++){
            int newK;
            long long penalty=0;
            if(prevState==-1){
                newK=1;
            }
            // If we are changing state then pay the transition cost
            else if(prevState!=j){
                penalty=1LL*transitionCost[prevState][j];
                newK=1;
            }
            // If we are not chnaging the state then pay decay and also update k
            else{
                penalty=1LL*decay[j]*oldK;
                newK=oldK+1;
            }
            // Calculate and update the answer
            long long currAns=events[idx][j]-penalty+find(idx+1,j,n,newK,decay,events,transitionCost);
            ans=max(ans,currAns);
        }
        // Return the answer
        return ans;
    }
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        int n=events.size();
        return find(0,-1,n,0,decay,events,transitionCost);
    }
};
// 2.Memoization
// Time:- O(n²)
// Space:- O(n²)
// AC
class Solution {
public:
    long long find(int idx,int prevState,int n,int oldK,vector<int>&decay,vector<vector<int>>&events,vector<vector<int>>&transitionCost,vector<vector<vector<long long>>>&dp){
        // Base Case
        if(idx>=n){
            return 0;
        }
        // Return if answer for this state has already been calculated
        if(dp[idx][prevState+1][oldK]!=LLONG_MIN){
            return dp[idx][prevState+1][oldK];
        }
        // Initialize answer for this state
        long long ans=LLONG_MIN;
        // Try every possibility of jump
        for(int j=0;j<3;j++){
            int newK;
            long long penalty=0;
            if(prevState==-1){
                newK=1;
            }
            // If we are changing state then pay the transition cost
            else if(prevState!=j){
                penalty=1LL*transitionCost[prevState][j];
                newK=1;
            }
            // If we are not chnaging the state then pay decay and also update k
            else{
                penalty=1LL*decay[j]*oldK;
                newK=oldK+1;
            }
            // Calculate and update the answer
            long long currAns=events[idx][j]-penalty+find(idx+1,j,n,newK,decay,events,transitionCost,dp);
            ans=max(ans,currAns);
        }
        // Return and store the answer
        return dp[idx][prevState+1][oldK]=ans;
    }
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        int n=events.size();
        vector<vector<vector<long long>>>dp(n,vector<vector<long long>>(4,vector<long long>(n+1,LLONG_MIN)));
        return find(0,-1,n,0,decay,events,transitionCost,dp);
    }
};
// 3.Tabulated
// Time:- O(n²)
// Space:- O(n²)
// AC
class Solution {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        // Initialize the size
        int n=events.size();
        // Initialize an empty dp vector
        vector<vector<vector<long long>>>dp(n+1,vector<vector<long long>>(4,vector<long long>(n+1,0)));
        // Start from the last index
        for(int i=n-1;i>=0;i--){
            for(int j=-1;j<3;j++){
                for(int k=0;k<=i;k++){
                    long long ans=LLONG_MIN;
                    for(int l=0;l<3;l++){
                        int newK;
                        long long penalty=0;
                        if(j==-1){
                            newK=1;
                        }
                        else if(j!=l){
                            penalty=1LL*transitionCost[j][l];
                            newK=1;
                        }
                        else{
                            penalty=1LL*decay[l]*k;
                            newK=k+1;
                        }
                        long long currAns=events[i][l]-penalty+dp[i+1][l+1][newK];
                        ans=max(ans,currAns);
                    }
                    // Store the answer
                    dp[i][j+1][k]=ans;
                }
            }
        }
        // Return the final answer
        return dp[0][0][0];
    }
};
// 4.Space Optimized
// Time:- O(n²)
// Space:- O(n)
// AC
class Solution {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        // Initialize the size
        int n=events.size();
        vector<vector<long long>>next(4,vector<long long>(n+1,0));
        vector<vector<long long>>curr(4,vector<long long>(n+1,0));
        // Start from the last index
        for(int i=n-1;i>=0;i--){
            for(int j=-1;j<3;j++){
                for(int k=0;k<=i;k++){
                    long long ans=LLONG_MIN;
                    for(int l=0;l<3;l++){
                        int newK;
                        long long penalty=0;
                        if(j==-1){
                            newK=1;
                        }
                        else if(j!=l){
                            penalty=1LL*transitionCost[j][l];
                            newK=1;
                        }
                        else{
                            penalty=1LL*decay[l]*k;
                            newK=k+1;
                        }
                        long long currAns=events[i][l]-penalty+next[l+1][newK];
                        ans=max(ans,currAns);
                    }
                    // Store the answer
                    curr[j+1][k]=ans;
                }
            }
            next=curr;
        }
        // Return the final answer
        return next[0][0];
    }
};
