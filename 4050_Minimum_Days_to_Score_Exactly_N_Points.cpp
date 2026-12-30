// 1.Pure Recursive
// Time:- O(2ⁿ)
// Space:- O(n)
// TLE
class Solution {
public:
    int find(int score,int streak,int n){
        // If score is achieved then return 0
        if(score==n){
            return 0;
        }
        // Return 1e9 as infinity if we have overshot our target
        if(score>n){
            return 1e9;
        }
        // Option 1:- Continue our current streak
        int continueStreak=1+find(score+streak+1,streak+1,n);
        // Option 2:- Skip this day if and only if we have a streak>0
        int skip=1e9;
        if(streak>0){
            skip=1+find(score,0,n);
        }
        // Return minimum of both the options
        return min(skip,continueStreak);
    }
    int minDays(int n) {
        return find(0,0,n);
    }
};
// 2.Memoized
// Time:- O(n√n)
// Space:- O(n√n)
// TLE
class Solution {
public:
    int find(int score,int streak,int n,vector<vector<int>>&dp){
        // If score is achieved then return 0
        if(score==n){
            return 0;
        }
        // Return 1e9 as infinity if we have overshot our target
        if(score>n){
            return 1e9;
        }
        // If already calculated then return immediately
        if(dp[score][streak]!=-1){
            return dp[score][streak];
        }
        // Option 1:- Continue our current streak
        int continueStreak=1+find(score+streak+1,streak+1,n,dp);
        // Option 2:- Skip this day if and only if we have a streak>0
        int skip=1e9;
        if(streak>0){
            skip=1+find(score,0,n,dp);
        }
        // Return and store minimum of both the options
        return dp[score][streak]=min(skip,continueStreak);
    }
    int minDays(int n) {
        // Maximum streak has uper bound of √(2n)
        vector<vector<int>>dp(n+1,vector<int>(sqrt(2*n)+2,-1));
        return find(0,0,n,dp);
    }
};
// 3.Tabulated
// Time:- O(n√n)
// Space:- O(n√n)
// MLE
class Solution {
public:
    int minDays(int n) {
        // Maximum streak has uper bound of √(2n)
        int maxStreak=sqrt(2*n)+2;
        vector<vector<int>>dp(n+1,vector<int>(maxStreak,1e9));
        // Base Case from recursion
        for(int i=0;i<maxStreak;i++){
            dp[n][i]=0;
        }
        for(int i=n-1;i>=0;i--){
            for(int j=0;j<maxStreak;j++){
                // Option 1 from our recursion
                int continueStreak=1e9;
                if(i+j+1<=n&&j+1<maxStreak){
                    continueStreak=1+dp[i+j+1][j+1];
                }
                // Option 2 from our recursion
                int skip=1e9;
                if(j>0){
                    skip=1+dp[i][0];
                }
                dp[i][j]=min(continueStreak,skip);
            }
        }
        // Return the final asnwer
        return dp[0][0];
    }
};
// 4.Space Optimized
// Time:- O(n√n)
// Space:- O(n)
// AC
class Solution {
public:
    int minDays(int n) {
        // Maximum streak has uper bound of √(2n)
        int maxStreak=sqrt(2*n)+2;
        // Since j can only go up to maxStreak - 1, we never need a row more than maxStreak positions ahead.
        // Therefore, we can use a circular DP array containing only maxStreak + 1 rows.
        int mod=maxStreak+1;
        vector<vector<int>>dp(mod,vector<int>(maxStreak,1e9));
        // Base Case from recursion
        for(int i=0;i<maxStreak;i++){
            dp[n%mod][i]=0;
        }
        for(int i=n-1;i>=0;i--){
            for(int j=0;j<maxStreak;j++){
                // Option 1 from our recursion
                int continueStreak=1e9;
                if(i+j+1<=n&&j+1<maxStreak){
                    continueStreak=1+dp[(i+j+1)%mod][j+1];
                }
                // Option 2 from our recursion
                int skip=1e9;
                if(j>0){
                    skip=1+dp[i%mod][0];
                }
                dp[i%mod][j]=min(continueStreak,skip);
            }
        }
        // Return the final asnwer
        return dp[0][0];
    }
};
// 5.Optimized
// Time:- O(n√n)
// Space:- O(n)
// AC
class Solution {
public:
    int minDays(int n) {
        vector<int> dp(n + 1, 1e9);
        dp[0] = 0;

        for (int s = 1; s <= n; s++) {
            for (int k = 1; k * (k + 1) / 2 <= s; k++) {
                int points = k * (k + 1) / 2;
                if (points == s) {
                    // Reached s in a single streak (no skip needed)
                    dp[s] = min(dp[s], k);
                } else {
                    // Previous score + 1 skip day + k earning days
                    dp[s] = min(dp[s], dp[s - points] + 1 + k);
                }
            }
        }

        return dp[n];
    }
};
