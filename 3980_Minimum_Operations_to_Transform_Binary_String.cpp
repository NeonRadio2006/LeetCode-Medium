// 1.Pure Recursive
// Time:- O(2ⁿ)
// Space:- O(n) [Recursion stack space]
// TLE 
class Solution {
public:
    // Mask fucntion
    int mask(char a,char b){
        return ((a-'0')<<1)|(b-'0');
    }
    int find(int i,int n,string&s1,string&s2,vector<vector<int>>&cost){
        // Base Case
        if(i==n){
            return 0;
        }
        // Initialize answer with 1e9
        int ans=1e9;
        // Case 1:- Handling one index
        // If this index is already equal then we require 0 operations
        if(s1[i]==s2[i]){
            ans=min(ans,find(i+1,n,s1,s2,cost));
        }
        // If this index is not equal to it's target and it is 0 then it takes 1 operation
        else if(s1[i]=='0'&&s2[i]=='1'){
            ans=min(ans,1+find(i+1,n,s1,s2,cost));
        }
        // Case 2:- Handling pairs:-
        // Converting the pair s1(i,i+1) to s2(i,i+1)
        if(i<n-1){
            int from=mask(s1[i],s1[i+1]);
            int to=mask(s2[i],s2[i+1]);
            ans=min(ans,cost[from][to]+find(i+2,n,s1,s2,cost));
        }
        // Considering that s1[i-1] is already has already reached the target
        if(i>=1){
            int from=mask(s2[i-1],s1[i]);
            int to=mask(s2[i-1],s2[i]);
            ans=min(ans,cost[from][to]+find(i+1,n,s1,s2,cost));
        }
        // Return the final answer
        return ans;
    }
    int minOperations(string s1, string s2) {
        // Initialize the length of the strings
        int n=s1.length();
        // We will store all the 2 length operations as we are intrested in pair operations
        // cost[i][j] denotes number of operation required to convert pair i to j where i and j are indices (imagine indices as their binary representation through string)
        vector<vector<int>>cost={{0,1,1,2},{2,0,3,1},{2,3,0,1},{1,2,2,0}};
        int ans=find(0,n,s1,s2,cost);
        // If ans is still infinity then return -1
        if(ans>=1e9){
            return -1;
        }
        // Return the final answer
        return ans;
    }
};
// 2.Memoized
// Time:- O(n)
// Space:- O(2n) [Recursion stack space + dp vector]
// AC
class Solution {
public:
    // Mask fucntion
    int mask(char a,char b){
        return ((a-'0')<<1)|(b-'0');
    }
    int find(int i,int n,string&s1,string&s2,vector<vector<int>>&cost,vector<int>&dp){
        // Base Case
        if(i==n){
            return 0;
        }
        // If result is alredy computed then return immediately
        if(dp[i]!=-1){
            return dp[i];
        }
        // Initialize answer with 1e9
        int ans=1e9;
        // Case 1:- Handling one index
        // If this index is already equal then we require 0 operations
        if(s1[i]==s2[i]){
            ans=min(ans,find(i+1,n,s1,s2,cost,dp));
        }
        // If this index is not equal to it's target and it is 0 then it takes 1 operation
        else if(s1[i]=='0'&&s2[i]=='1'){
            ans=min(ans,1+find(i+1,n,s1,s2,cost,dp));
        }
        // Case 2:- Handling pairs:-
        // Converting the pair s1(i,i+1) to s2(i,i+1)
        if(i<n-1){
            int from=mask(s1[i],s1[i+1]);
            int to=mask(s2[i],s2[i+1]);
            ans=min(ans,cost[from][to]+find(i+2,n,s1,s2,cost,dp));
        }
        // Considering that s1[i-1] is already has already reached the target
        if(i>=1){
            int from=mask(s2[i-1],s1[i]);
            int to=mask(s2[i-1],s2[i]);
            ans=min(ans,cost[from][to]+find(i+1,n,s1,s2,cost,dp));
        }
        // Return and store the final answer
        return dp[i]=ans;
    }
    int minOperations(string s1, string s2) {
        // Initialize the length of the strings
        int n=s1.length();
        // We will store all the 2 length operations as we are intrested in pair operations
        // cost[i][j] denotes number of operation required to convert pair i to j where i and j are indices (imagine indices as their binary representation through string)
        vector<vector<int>>cost={{0,1,1,2},{2,0,3,1},{2,3,0,1},{1,2,2,0}};
        vector<int>dp(n,-1);
        int ans=find(0,n,s1,s2,cost,dp);
        // If ans is still infinity then return -1
        if(ans>=1e9){
            return -1;
        }
        // Return the final answer
        return ans;
    }
};
// 3.Tabulated
// Time:- O(n)
// Space:- O(n) [dp vector] 
// AC
class Solution {
public:
    // Mask fucntion
    int mask(char a,char b){
        return ((a-'0')<<1)|(b-'0');
    }
    int minOperations(string s1, string s2) {
        // Initialize the length of the strings
        int n=s1.length();
        // We will store all the 2 length operations as we are intrested in pair operations
        // cost[i][j] denotes number of operation required to convert pair i to j where i and j are indices (imagine indices as their binary representation through string)
        vector<vector<int>>cost={{0,1,1,2},{2,0,3,1},{2,3,0,1},{1,2,2,0}};
        vector<int>dp(n+1,0);
        for(int i=n-1;i>=0;i--){
            // Initialize answer with 1e9
            int ans=1e9;
            // Case 1:- Handling one index
            // If this index is already equal then we require 0 operations
            if(s1[i]==s2[i]){
                ans=min(ans,dp[i+1]);
            }
            // If this index is not equal to it's target and it is 0 then it takes 1 operation
            else if(s1[i]=='0'&&s2[i]=='1'){
                ans=min(ans,1+dp[i+1]);
            }
            // Case 2:- Handling pairs:-
            // Converting the pair s1(i,i+1) to s2(i,i+1)
            if(i<n-1){
                int from=mask(s1[i],s1[i+1]);
                int to=mask(s2[i],s2[i+1]);
                ans=min(ans,cost[from][to]+dp[i+2]);
            }
            // Considering that s1[i-1] is already has already reached the target
            if(i>=1){
                int from=mask(s2[i-1],s1[i]);
                int to=mask(s2[i-1],s2[i]);
                ans=min(ans,cost[from][to]+dp[i+1]);
            }
            // Store the final answer
            dp[i]=ans;
        }
        int ans=dp[0];
        // If ans is still infinity then return -1
        if(ans>=1e9){
            return -1;
        }
        // Return the final answer
        return ans;
    }
};
// 4.Space Optimized
// Time:- O(n)
// Space:- O(1)  
// AC
class Solution {
public:
    // Mask fucntion
    int mask(char a,char b){
        return ((a-'0')<<1)|(b-'0');
    }
    int minOperations(string s1, string s2) {
        // Initialize the length of the strings
        int n=s1.length();
        // We will store all the 2 length operations as we are intrested in pair operations
        // cost[i][j] denotes number of operation required to convert pair i to j where i and j are indices (imagine indices as their binary representation through string)
        vector<vector<int>>cost={{0,1,1,2},{2,0,3,1},{2,3,0,1},{1,2,2,0}};
        // We only need the next and next to next entry for every iteration
        // So initialize both of them to 0 according to the base case of recursion
        int next1=0,next2=0;
        for(int i=n-1;i>=0;i--){
            // Initialize answer with 1e9
            int ans=1e9;
            // Case 1:- Handling one index
            // If this index is already equal then we require 0 operations
            if(s1[i]==s2[i]){
                ans=min(ans,next1);
            }
            // If this index is not equal to it's target and it is 0 then it takes 1 operation
            else if(s1[i]=='0'&&s2[i]=='1'){
                ans=min(ans,1+next1);
            }
            // Case 2:- Handling pairs:-
            // Converting the pair s1(i,i+1) to s2(i,i+1)
            if(i<n-1){
                int from=mask(s1[i],s1[i+1]);
                int to=mask(s2[i],s2[i+1]);
                ans=min(ans,cost[from][to]+next2);
            }
            // Considering that s1[i-1] is already has already reached the target
            if(i>=1){
                int from=mask(s2[i-1],s1[i]);
                int to=mask(s2[i-1],s2[i]);
                ans=min(ans,cost[from][to]+next1);
            }
            // Update next1 and next 2
            next2=next1;
            next1=ans;
        }
        // At last iteration answer gets stored in next1
        int ans=next1;
        // If ans is still infinity then return -1
        if(ans>=1e9){
            return -1;
        }
        // Return the final answer
        return ans;
    }
};
// 5.Greedy
// Time:- O(n)
// Space:- O(1)  
// AC
class Solution {
public:
    int minOperations(string s1,string s2){
        int n=s1.size(),ans=0;
        if(n==1&&s1=="1"&&s2=="0")return -1;
        for(int i=0;i<n;i++){
            if(s1[i]=='0'&&s2[i]=='1'){
                ans++; // flip 0 to 1
            }else if(s1[i]=='1'&&s2[i]=='0'){
                // remove two adjacent 1's together if possible
                if(i+1<n&&s1[i+1]=='1'&&s2[i+1]=='0'){
                    ans++;
                    i++;
                }else{
                    ans+=2; // create one more 1 then remove both
                }
            }
        }
        return ans;
    }
};
